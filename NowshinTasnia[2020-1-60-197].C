//Lab Assignment: Menu-based Simulation for CPU Scheduling Algorithms
//Name : Nowshin Tasnia
//ID : 2020-1-60-197
//CSE325; Section : 3
#include<stdio.h>
float w1,w2,w3,w4,w5,w6,w7;
void FCFS()
{
    printf("\tYou have chosen First Come First Serve Scheduling Algorithm.\n");
    int processid[20], burst[20], wait[20], n, i;
    float totalwait=0.0, totalTurnAround= 0.0;
    float avgTurn,avgWait;

    printf("Enter number of process:");
    scanf("%d",&n);

    printf("\nEnter Burst Time:\n");
    for(i=0;i<n;i++)
    {
        printf("P%d:",i+1);
        scanf("%d",&burst[i]);
        processid[i]=i+1;
    }

    wait[0]=0;
    for(i=1; i<n; i++)
    {
        wait[i]= burst[i-1]+ wait[i-1];
    }

    printf("Process ID\tBurst Time\tWaiting Time\tTurnAround Time\n");

    for(i=0; i<n; i++)
    {
        printf("%d\t\t", processid[i]);
        printf("%d\t\t", burst[i]);
        printf("%d\t\t", wait[i]);

        printf("%d\t\t\n", burst[i]+wait[i]);
        totalwait += wait[i];
        totalTurnAround += (wait[i]+burst[i]);
    }

    avgWait = totalwait/n;
    avgTurn = totalTurnAround/n;

    printf("Average waiting time= %.4f\n",avgWait);w1=avgWait;
    printf("Average turnaround time= %.4f\n",avgTurn);
    //return avgWait;
}
void SJFNP()
{
    printf("\tYou have chosen Non-preemptive Shortest Job First Scheduling Algorithm.\n");
    int processid[20], burst[20], wait[20], turn[20], n, i, j, temp;
    float totalwait=0.0, totalTurnAround= 0.0;
    float avgTurn,avgWait;
    printf("Enter number of process:");
    scanf("%d",&n);
    printf("\nEnter Burst Time:\n");
    for(i=0;i<n;i++)
    {
        printf("P%d:",i+1);
        scanf("%d",&burst[i]);
        processid[i]=i+1;
    }
    //sorting of burst times
    for(i=0;i<n;i++)
    {
        int pos=i;
        for(j=i+1;j<n;j++)
        {
            if(burst[j]<burst[pos])
                pos=j;
        }

        temp=burst[i];
        burst[i]=burst[pos];
        burst[pos]=temp;

        temp=processid[i];
        processid[i]=processid[pos];
        processid[pos]=temp;
    }

    wait[0]=0;
    //finding the waiting time of all the processes
    for(i=1;i<n;i++)
    {
        wait[i]=0;
        for(j=0;j<i;j++)
             //individual WAIT by adding BURST of all previous completed processes
            wait[i]+=burst[j];

        //total waiting time
        totalwait+=wait[i];
    }

    //average waiting time
    avgWait=(float)totalwait/n;
    printf("Process ID\tBurst Time\tWaiting Time\tTurnAround Time\n");
    for(i=0; i<n; i++)
    {
        printf("P%d\t\t", processid[i]);
        printf("%d\t\t", burst[i]);
        printf("%d\t\t", wait[i]);

        printf("%d\t\t\n", burst[i]+wait[i]);
        totalwait += wait[i];
        totalTurnAround += (wait[i]+burst[i]);
    }

    avgTurn = totalTurnAround/n;

    printf("Average waiting time= %.4f\n",avgWait);w2=avgWait;
    printf("Average turnaround time= %.4f\n",avgTurn);
    //return avgWait;
}
void SJFP()
{
    printf("\tYou have chosen Preemptive Shortest Job First Scheduling Algorithm.\n");
    int processid[20], burst[20], arrival[20], tmp[20];
    int n, i, j, temp, endTime, smallest, remain=0, time;
    float totalwait=0.0, totalTurnAround= 0.0;

    printf("Enter number of process:");
    scanf("%d",&n);

    printf("\nEnter Arrival Time:\n");
    for(j=0;j<n;j++)
    {
        printf("P%d:",j+1);
        scanf("%d",&arrival[j]);
    }

    printf("\nEnter Burst Time:\n");
    for(j=0;j<n;j++)
    {
        printf("P%d:",j+1);
        scanf("%d",&burst[j]);
        tmp[j]=burst[j];
    }

     printf("\n\nProcess ID\tWaiting Time\tTurnaround Time");
     tmp[19]=9999;

     for(time=0;remain!=n;time++)
     {
         smallest=9;
         for(i=0;i<n;i++)
         {
             if(arrival[i]<=time && tmp[i]<tmp[smallest] && tmp[i]>0)
             {
                smallest=i;
             }
         }
         tmp[smallest]--;
         if(tmp[smallest]==0)
         {
             remain++;
             endTime=time+1;
             printf("\nP%d\t\t%d\t\t%d",smallest+1,endTime-burst[smallest]-arrival[smallest],endTime-arrival[smallest]);

             totalwait+=endTime-burst[smallest]-arrival[smallest];
             totalTurnAround+=endTime-arrival[smallest];
         }
     }
     printf("\n\nAverage waiting time = %.4f\n",totalwait*1.0/n);w3=totalwait*1.0/n;
     printf("Average Turnaround time = %.4f\n",totalTurnAround*1.0/5);
     //return (totalwait*1.0/n);
}
void RRNP()
{
    printf("\tYou have chosen Non-preemptive Round Robin Scheduling Algorithm.\n");
    int processid[20], arrival[20], burst[20], wait[20], tmp[20], n, end, i, j, quantum;;
    float totalwait=0.0, totalTurnAround= 0.0;
    float avgTurn,avgWait;
    int  smallest, count = 0, total=0;

    printf("Enter number of process:");
    scanf("%d",&n);
    int x=n;
    for(j=0;j<n;j++){arrival[j]=0;}
    printf("\nEnter Burst Time:\n");
    for(j=0;j<n;j++)
    {
        printf("P%d:",j+1);
        scanf("%d",&burst[j]);
        tmp[j]=burst[j];
        processid[j]=j+1;
    }

    printf("Enter Time Quantum:");
    scanf("%d", &quantum);

    printf("\nProcess ID\tBurst Time\tWaiting Time\tTurnAround Time");
    for(total=0, i = 0; x!=0; )
    {
        // define the conditions
        if(tmp[i] <= quantum && tmp[i] > 0)
        {
            total = total + tmp[i];
            tmp[i] = 0;
            count=1;
        }
        else if(tmp[i] > 0)
        {
            tmp[i] = tmp[i] - quantum;
            total  += quantum;
        }
        if(tmp[i]==0 && count==1)
        {
            x--; //decrement the process no.
            printf("\nP%d  \t\t%d\t\t%d\t \t%d", i+1, burst[i],
                   total-arrival[i]-burst[i],
                   total-arrival[i] );
            totalwait += (total-arrival[i]-burst[i]);
            totalTurnAround += total -arrival[i];
            count =0;
        }
        if(i==n-1)
        {
            i=0;
        }
        else if(arrival[i+1]<=total)
        {
            i++;
        }
        else
        {
            i=0;
        }
    }
    avgWait = totalwait * 1.0 / n;
    avgTurn = totalTurnAround * 1.0 / n;
    printf("\nAverage Waiting Time: %.4f", avgWait);w4=avgWait;
    printf("\nAvg Turnaround Time: %.4f", avgTurn);
    //return avgWait;
}
void RRP()
{
    printf("\tYou have chosen Preemptive Round Robin Scheduling Algorithm.\n");
    int processid[20], arrival[20], burst[20], wait[20], tmp[20];
    int totalwait=0.0, totalTurnAround= 0.0;
    int  remain, count = 0, flag=0, n, end, i, j, quantum;

    printf("Enter number of process:");
    scanf("%d",&n);
    remain=n;
    printf("\nEnter Arrival Time:\n");
    for(j=0;j<n;j++)
    {
        printf("P%d:",j+1);
        scanf("%d",&arrival[j]);
        processid[j]=j+1;
    }

    printf("\nEnter Burst Time:\n");
    for(j=0;j<n;j++)
    {
        printf("P%d:",j+1);
        scanf("%d",&burst[j]);
        tmp[j]=burst[j];
        processid[j]=j+1;
    }

    printf("Enter Time Quantum:");
    scanf("%d", &quantum);
    printf("\nProcess ID\tBurst Time\tWaiting Time\tTurnAround Time\n");
    for(i=0,count=0;remain!=0;)
    {
    if(tmp[count]<=quantum && tmp[count]>0)
    {
        i+=tmp[count];
        tmp[count]=0;
        flag=1;
    }
    else if(tmp[count]>0)
    {
        tmp[count]-=quantum;
        i+=quantum;
    }
    if(tmp[count]==0 && flag==1)
    {
        remain--;

        printf("P%d\t\t", count+1);
        printf("%d\t\t", burst[count]);
        printf("%d\t\t", i-arrival[count]-burst[count]);
        printf("%d\t\t\n", i-arrival[count]);

        totalwait += i-arrival[count]-burst[count];
        totalTurnAround += i-arrival[count];
        flag=0;
    }
    if(count==n-1) {count=0;}
    else if(arrival[count+1]<=i) {count++;}
    else {count=0;}
    }
    printf("\nAverage Waiting Time= %.4f\n",totalwait*1.0/n);w5=totalwait*1.0/n;
    printf("Avg Turnaround Time = %.4f",totalTurnAround*1.0/n);

    //return (totalwait*1.0/n);
}
void PSNP()
{
    printf("\tYou have chosen Non-preemptive Priority Scheduling Algorithm.\n");
    int processid[20], burst[20], wait[20], turn[20], priority[20], temp[20];
    int n, i, j, tmp, total=0, position, count=0, t, short_p;
    float totalwait=0.0, totalTurnAround= 0.0;
    float avgTurn,avgWait;

    printf("Enter number of process:");
    scanf("%d",&n);

    printf("\nEnter Burst Time:\n");
    for(i=0;i<n;i++)
    {
        printf("P%d:",i+1);
        scanf("%d",&burst[i]);
        temp[i]=burst[i];
        processid[i]=i+1;
    }
    printf("\nEnter Priority:\n");
    for(i=0;i<n;i++)
    {
        printf("P%d:",i+1);
        scanf("%d",&priority[i]);
        processid[i]=i+1;
    }

    priority[19] =10000;
    for(t=0;count!=n;t++)
    {
        short_p=19;
        for(i=0;i<n;i++)
        {
            if(priority[short_p] > priority[i] &&  burst[i] > 0)
            {
                short_p=i;
            }
        }

        burst[short_p] -= 1;
        if(burst[short_p]==0)
        {
            count++;
            wait[short_p] =t+1 - temp[short_p];
            turn[short_p] =t+1;
            totalwait += wait[short_p];
            totalTurnAround += turn[short_p];

        }
    }
    avgWait=totalwait/n;
    avgTurn=totalTurnAround/n;
    printf("\nProcess ID\tBurst Time\tWaiting Time\tTurnAround Time\n");
    for(i=0; i<n; i++)
    {
        printf("P%d\t\t", processid[i]);
        printf("%d\t\t", temp[i]);
        printf("%d\t\t", wait[i]);
        printf("%d\t\t\n", turn[i]);
    }

    printf("Avg waiting time of the process  is %.4f\n",avgWait);w6=avgWait;
    printf("Avg turn around time of the process is %.4f\n",avgTurn);
    //return avgWait;
}
void PSP()
{
    printf("\tYou have chosen Preemptive Priority Scheduling Algorithm.\n");
    int processid[20], burst[20], arrival[20], wait[20], turn[20], priority[20], temp[20];
    int n, i, j, tmp, total=0, position, count=0, t, short_p;
    float totalwait=0.0, totalTurnAround= 0.0;
    float avgTurn,avgWait;

    printf("Enter number of process:");
    scanf("%d",&n);

    printf("\nEnter Arrival Time:\n");
    for(i=0;i<n;i++)
    {
        printf("P%d:",i+1);
        scanf("%d",&arrival[i]);
        processid[i]=i+1;
    }

    printf("\nEnter Burst Time:\n");
    for(i=0;i<n;i++)
    {
        printf("P%d:",i+1);
        scanf("%d",&burst[i]);
        temp[i]=burst[i];
        processid[i]=i+1;
    }
    printf("\nEnter Priority:\n");
    for(i=0;i<n;i++)
    {
        printf("P%d:",i+1);
        scanf("%d",&priority[i]);
        processid[i]=i+1;
    }

    priority[19] =10000;
    for(t=0;count!=n;t++)
    {
        short_p=19;
        for(i=0;i<n;i++)
        {
            if(priority[short_p] > priority[i] && arrival[i] <= t && burst[i] > 0)
            {
                short_p=i;
            }
        }

        burst[short_p] -= 1;
        if(burst[short_p]==0)
        {
            count++;
            wait[short_p] =t+1-arrival[short_p] - temp[short_p];
            turn[short_p] =t+1-arrival[short_p];
            totalwait += wait[short_p];
            totalTurnAround += turn[short_p];

        }
    }
    avgWait=totalwait/n;
    avgTurn=totalTurnAround/n;
    printf("\nProcess ID\tBurst Time\tWaiting Time\tTurnAround Time\n");
    for(i=0; i<n; i++)
    {
        printf("P%d\t\t", processid[i]);
        printf("%d\t\t", temp[i]);
        printf("%d\t\t", wait[i]);
        printf("%d\t\t\n", turn[i]);
    }

    printf("Avg waiting time of the process  is %.4f\n",avgWait);w7=avgWait;
    printf("Avg turn around time of the process is %.4f\n",avgTurn);
    //return avgWait;
}

void comparison()
{
    int ans1,ans2,i,j;
    printf("Choose any two of them\n");
    scanf("%d %d",&i, &j);
    if(i==1){FCFS();ans1=w1;}
    else if(i==2){SJFNP();ans1=w2;}
    else if(i==3){SJFP();ans1=w3;}
    else if(i==4){RRNP();ans1=w4;}
    else if(i==5){RRP();ans1=w5;}
    else if(i==6){PSNP();ans1=w6;}
    else if(i==7){PSP();ans1=w7;}

    if(j==1){FCFS();ans2=w1;}
    else if(j==2){SJFNP();ans2=w2;}
    else if(j==3){SJFP();ans2=w3;}
    else if(j==4){RRNP();ans2=w4;}
    else if(j==5){RRP();ans2=w5;}
    else if(j==6){PSNP();ans2=w6;}
    else if(j==7){PSP();ans2=w7;}

    if(ans1<ans2)printf("The first algorithm you chosen is better than the other.\n");
    else if(ans1>ans2)printf("The second algorithm you chosen is better than the other.\n");
    else printf("These two algorithms are having similar average waiting time.\n");
}

int main()
{
    int choice;
    char ch;
    printf("Choose from the menu\nWhich algorithm you want to calculate!\n");
    printf("\t1. First Come First Serve\n");
    printf("\t2. Non-Preemptive Shortest Job First \n");
    printf("\t3. Preemptive Shortest Job First \n");
    printf("\t4. Non-Preemptive Round Robin \n");
    printf("\t5. Preemptive Round Robin\n");
    printf("\t6. Non-Preemptive Priority Scheduling \n");
    printf("\t7. Preemptive Priority Scheduling \n");
    printf("\t8. Comparison of Algorithms \n");
    scanf("%d",&choice);
    switch(choice)
    {
    case 1:{FCFS();break;}
    case 2:{SJFNP();break;}
    case 3:{SJFP();break;}
    case 4:{RRNP();break;}
    case 5:{RRP();break;}
    case 6:{PSNP();break;}
    case 7:{PSP();break;}
    case 8:{comparison();break;}
    default:{printf("Wrong choice !!");break;}
    }
}
//Name : Nowshin Tasnia
//ID : 2020-1-60-197
//CSE325; Section : 3
