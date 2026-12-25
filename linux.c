///////LINUX CODE//////// 
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int main()
{
int serial_port;
struct termios tty;

char read_buf[256];

char time_str[20] = "Unknown";
char date_str[20] = "Unknown";

char pending_id[13] = "";
int pending = 0;

serial_port = open("/dev/ttyUSB0", O_RDONLY);

if(serial_port < 0)
{
    printf("Error opening serial port\n");
    return 1;
}

tcgetattr(serial_port, &tty);

cfsetispeed(&tty, B9600);
cfsetospeed(&tty, B9600);

tty.c_cflag &= ~PARENB;
tty.c_cflag &= ~CSTOPB;
tty.c_cflag &= ~CSIZE;
tty.c_cflag |= CS8;
tty.c_cflag |= CREAD | CLOCAL;

tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
tty.c_iflag &= ~(IXON | IXOFF | IXANY);
tty.c_oflag &= ~OPOST;

tty.c_cc[VTIME] = 10;
tty.c_cc[VMIN] = 0;

tcsetattr(serial_port, TCSANOW, &tty);

printf("RFID ATTENDANCE SYSTEM STARTED\n");
printf("Waiting for card...\n");

char ch;
int pos = 0;

while(1)
{
    int n = read(serial_port, &ch, 1);
if(n > 0)
    {
        if(ch == '\n')
        {
            read_buf[pos] = '\0';

            char *p;

            /* Receive RTC time */
            p = strstr(read_buf, "Time :");

            if(p != NULL)
            {
                sscanf(p + 6, "%19s", time_str);
            }

            /* Receive RTC date */
            p = strstr(read_buf, "Date :");

            if(p != NULL)
            {
                sscanf(p + 6, "%19s", date_str);

                /*
                   Process RFID only after receiving
                   the latest RTC time and date.
                */

                if(pending == 1)
                {
                    char name[50] = "";
                    char db_line[150];
                    int found = 0;

                    FILE *fp = fopen("data.txt", "r");

                    if(fp == NULL)
                    {
                        printf("Error opening data.txt\n");
                        close(serial_port);
                        return 1;
                    }

                    /* Check RFID ID in database */
                    while(fgets(db_line, sizeof(db_line), fp))
                    {
                        char db_id[13];

                        if(sscanf(db_line, "%12s %49[^\n]",
                                  db_id, name) == 2)
                        {
                            if(strcmp(db_id, pending_id) == 0)
                            {
                                found = 1;
                                break;
                            }
                        }
                    }

                    fclose(fp);

                    if(found == 1)
                    {
                        char last_status[4] = "";
                        char log_line[256];

                        char log_id[13];
                        char log_date[20];
                        char log_status[4];

                        FILE *log = fopen("attendance.log", "r");
 if(log != NULL)
                        {
                            while(fgets(log_line, sizeof(log_line), log))
                            {
                                char *id_ptr;
                                char *date_ptr;

                                id_ptr = strstr(log_line, "ID: ");
                                date_ptr = strstr(log_line, "Date: ");

                                if(id_ptr != NULL && date_ptr != NULL)
                                {
                                    if(sscanf(id_ptr + 4,
                                              "%12s | Date: %19s | Status: %3s",
                                              log_id, log_date,
                                              log_status) == 3)
                                    {
                                        if(strcmp(log_id, pending_id) == 0 &&
                                           strcmp(log_date, date_str) == 0)
                                        {
                                            strcpy(last_status, log_status);
                                        }
                                    }
                                }
                            }

                            fclose(log);
                        }

                        /* Decide IN or OUT */
                        char current_status[4];

                        if(strcmp(last_status, "IN") == 0)
                        {
                            strcpy(current_status, "OUT");
                        }
                        else
                        {
                            strcpy(current_status, "IN");
                        }

                        /* Append attendance */
                        log = fopen("attendance.log", "a");

                        if(log == NULL)
                        {
                            printf("Error opening attendance.log\n");
                        }
                        else
                        {
                            fprintf(log,
                                    "Name: %s | ID: %s | Date: %s | Status: %s | Time: %s\n",
                                    name, pending_id, date_str,
                                    current_status, time_str);

                            fclose(log);

                            printf("\nAUTHORISED");
                            printf("Name: %s\n", name);
                            printf("ID: %s\n", pending_id);
                            printf("Date: %s\n", date_str);

                            if(strcmp(current_status, "IN") == 0)
                            {
                                printf("IN Time: %s\n", time_str);
                            }
                            else
                            {
                                printf("OUT Time: %s\n", time_str);
                            }
                                printf("\033[32mAttendance saved successfully.\033[0m\n\n");
 }
                    }
                    else
                    {
                          printf("\n\033[31mUNAUTHORISED CARD\033[0m\n");
                        //printf("\nUNAUTHORISED CARD\n");
                        printf("ID: %s\n\n", pending_id);
                    }

                    pending = 0;
                }
            }

            /* Receive RFID ID */
            p = strstr(read_buf, "RFID ID: ");

            if(p != NULL)
            {
                if(strlen(p + 9) >= 12)
                {
                    strncpy(pending_id, p + 9, 12);
                    pending_id[12] = '\0';

                    pending = 1;
                }
            }

            pos = 0;
        }
        else if(ch != '\r' && pos < 255)
        {
            read_buf[pos++] = ch;
        }
    }
}

close(serial_port);
return 0;
