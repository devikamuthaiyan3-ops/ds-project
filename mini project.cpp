#include <stdio.h>
#include <string.h>
#define MAX 50
#define TIME_LIMIT 5   
struct Complaint {
    int id;
    char details[100];
    int waitTime;
};

struct Complaint queue[MAX];
int front = -1, rear = -1;

void addComplaint() {
    if (rear == MAX - 1) {
        printf("\nQueue is FULL. Cannot add more complaints.\n");
        return;
    }

    struct Complaint c;
    printf("\nEnter Complaint ID: ");
    scanf("%d", &c.id);
    printf("Enter Complaint Details: ");
    scanf(" %[^\n]", c.details);
    c.waitTime = 0;

    if (front == -1) front = 0;

    queue[++rear] = c;
    printf("\nComplaint Added Successfully!\n");
}
void displayQueue() {
    if (front == -1) {
        printf("\nNo complaints in queue.\n");
        return;
    }

    printf("\nCurrent Complaints in Queue:\n");
    printf("---------------------------------------------\n");
    printf("ID\tWait Time\tDetails\n");

    for (int i = front; i <= rear; i++) {
        printf("%d\t%d min\t\t%s\n", queue[i].id, queue[i].waitTime, queue[i].details);
    }
    printf("---------------------------------------------\n");
}

void escalateComplaints() {
    if (front == -1) {
        printf("\nNo complaints to escalate.\n");
        return;
    }

    printf("\nChecking for escalation...\n");

    for (int i = front; i <= rear; i++) {
        queue[i].waitTime++;

        if (queue[i].waitTime >= TIME_LIMIT) {
            printf("\n? Complaint ID %d is ESCALATED! (Wait Time = %d min)\n",
                   queue[i].id, queue[i].waitTime);
        }
    }
}

void resolveComplaint() {
    if (front == -1) {
        printf("\nNo complaints to resolve.\n");
        return;
    }

    printf("\nComplaint ID %d is resolved and removed from the queue.\n",
           queue[front].id);

    front++;

    if (front > rear) {
        front = rear = -1;
    }
}
int main() {
    int choice;

    while (1) {
        printf("\n=============================================");
        printf("\n Queue Based Complaint Escalation System");
        printf("\n=============================================");
        printf("\n1. Add Complaint");
        printf("\n2. Display Complaints");
        printf("\n3. Simulate Time & Escalate");
        printf("\n4. Resolve Complaint");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addComplaint();
            break;
        case 2:
            displayQueue();
            break;
        case 3:
            escalateComplaints();
            break;
        case 4:
            resolveComplaint();
            break;
        case 5:
            printf("\nThank you! Exiting...\n");
            return 0;
        default:
            printf("\nInvalid choice. Try again.\n");
        }
    }
}

