#include <stdio.h>

int main()
{
    int n, i, j, choice, tq;
    int pid[20], bt[20], at[20], pr[20];
    int wt[20], tat[20], ct[20], rem[20];
    int done[20], time, count, min, pos;
    float avgwt, avgtat;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        printf("Enter PID, Burst Time, Arrival Time, Priority: ");
        scanf("%d%d%d%d", &pid[i], &bt[i], &at[i], &pr[i]);
        rem[i] = bt[i];
        done[i] = 0;
    }

    printf("\n1.FCFS\n2.SJF\n3.Priority\n4.Round Robin\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice == 4)
    {
        printf("Enter Time Quantum: ");
        scanf("%d", &tq);
    }

    time = 0;
    count = 0;

    if(choice == 4)
    {
        while(count < n)
        {
            pos = -1;

            for(i = 0; i < n; i++)
                if(rem[i] > 0 && at[i] <= time)
                {
                    pos = i;
                    break;
                }

            if(pos == -1)
            {
                time++;
                continue;
            }

            if(rem[pos] > tq)
            {
                time += tq;
                rem[pos] -= tq;
            }
            else
            {
                time += rem[pos];
                rem[pos] = 0;
                ct[pos] = time;
                count++;
            }
        }
    }
    else
    {
        while(count < n)
        {
            min = 99999;
            pos = -1;

            for(i = 0; i < n; i++)
            {
                if(done[i] == 0 && at[i] <= time)
                {
                    if(pos == -1 ||
                       (choice == 1 && at[i] < min) ||
                       (choice == 2 && bt[i] < min) ||
                       (choice == 3 && pr[i] < min))
                    {
                        min = (choice == 1) ? at[i] :
                              (choice == 2) ? bt[i] : pr[i];
                        pos = i;
                    }
                }
            }

            if(pos == -1)
            {
                time++;
                continue;
            }

            time += bt[pos];
            ct[pos] = time;
            done[pos] = 1;
            count++;
        }
    }

    avgwt = 0;
    avgtat = 0;

    printf("\nPID\tWT\tTAT\n");

    for(i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        avgwt += wt[i];
        avgtat += tat[i];

        printf("%d\t%d\t%d\n", pid[i], wt[i], tat[i]);
    }

    printf("Average Waiting Time = %.2f\n", avgwt/n);
    printf("Average Turnaround Time = %.2f\n", avgtat/n);

    return 0;
}