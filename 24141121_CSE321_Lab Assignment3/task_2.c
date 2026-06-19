#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>  

struct msg {
    long int type;
    char txt[6];
};

void otp_generator_process(int msgid, pid_t log_in_pid);
void mail_process(int msgid, pid_t otp_pid);
void log_in_process(int msgid);

int main() {
    key_t key = ftok("progfile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);
    
    if (msgid < 0) {
        perror("Message queue creation failed");
        exit(1);
    }

    log_in_process(msgid);

    msgctl(msgid, IPC_RMID, NULL);
    
    return 0;
}

void otp_generator_process(int msgid, pid_t log_in_pid) {
    struct msg message;

    msgrcv(msgid, &message, sizeof(message.txt), 1, 0);  
    printf("OTP generator received workspace name from log in: %s\n", message.txt);

    pid_t otp = getpid();
    sprintf(message.txt, "%d", otp);

    message.type = 2;  
    msgsnd(msgid, &message, sizeof(message.txt), 0);
    printf("OTP sent to log in from OTP generator: %s\n", message.txt);

    message.type = 3;  
    msgsnd(msgid, &message, sizeof(message.txt), 0);
    printf("OTP sent to mail from OTP generator: %s\n", message.txt);

    pid_t mail_pid = fork();
    if (mail_pid == 0) {
        mail_process(msgid, getpid());
        exit(0);
    }

    wait(NULL);  
}

void mail_process(int msgid, pid_t otp_pid) {
    struct msg message;

    msgrcv(msgid, &message, sizeof(message.txt), 3, 0);  
    printf("Mail received OTP from OTP generator: %s\n", message.txt);

    message.type = 4;  
    msgsnd(msgid, &message, sizeof(message.txt), 0);
    printf("OTP sent to log in from mail: %s\n", message.txt);
}

void log_in_process(int msgid) {
    struct msg message;
    char workspace[6];

    printf("Please enter the workspace name: ");
    scanf("%s", workspace);

    if (strcmp(workspace, "cse321") != 0) {
        printf("Invalid workspace name\n");
        exit(1);
    }

    message.type = 1;  
    strcpy(message.txt, workspace);
    msgsnd(msgid, &message, sizeof(message.txt), 0);
    printf("Workspace name sent to OTP generator from log in: %s\n", workspace);

    pid_t otp_pid = fork();
    if (otp_pid == 0) {
        otp_generator_process(msgid, getppid());
        exit(0);
    }

    wait(NULL);  

    msgrcv(msgid, &message, sizeof(message.txt), 2, 0);  
    printf("Log in received OTP from OTP generator: %s\n", message.txt);
    char otp_from_otp[6];
    strcpy(otp_from_otp, message.txt);

    msgrcv(msgid, &message, sizeof(message.txt), 4, 0);  
    printf("Log in received OTP from mail: %s\n", message.txt);
    char otp_from_mail[6];
    strcpy(otp_from_mail, message.txt);

    if (strcmp(otp_from_otp, otp_from_mail) == 0) {
        printf("OTP Verified\n");
    } else {
        printf("OTP Incorrect\n");
    }
}
