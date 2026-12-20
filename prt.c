#include<stdio.h>
#include<string.h>
struct participant
{
char participantname[20];
int participant_id;
float participant_marks;
};
void main()
{
struct participant p[20];
int n,i;
float avg,sum=0;
printf("enter the number of participant \n");
scanf("%d",&n);
for(i=0;i<n;i++)
{
printf("enter the details of participant %d\n",i+1);
printf("enter participant name:");
scanf("%s",p[i].participantname);
printf("enter participant id:");
scanf("%d",&p[i].participant_id);
printf("enter participant marks:");
scanf("%f",&p[i].participant_marks);
sum=sum+p[i].participant_marks;
}
avg=sum/n;
printf("print average score is");
printf("participants eligible for distinction:");
printf("\nPARTICIPANTNAME\t PARTICIPANT_ID\t PARTICIPANT_MARKS\t\t\n");
for(i=0;i<n;i++)
{
if(p[i].participant_marks>avg)
{
printf("%s\t%d\t%f\n",p[i].participantname,p[i].participant_id,p[i].participant_marks);
}
}
}
