#include <stdio.h>
#define NO_SCORE 5

typedef struct {
    char name[16];
    char surname[20];
    int score[NO_SCORE];
    float total;
} Student;

void readStudentData(Student *pStd);
void findTotalScore(Student *pStd);
float findAverage(Student s);
void findLessThanTen(Student s);

int main() {

    Student std[10];
    FILE *fp;
    int i;
    float avg;

    fp = fopen(".\\lab11\\no2\\std10.dat","wb");

    for(i=0;i<10;i++){
        printf("\nStudent %d\n",i+1);
        readStudentData(&std[i]);
        fwrite(&std[i], sizeof(Student), 1, fp);
    }
    fclose(fp);

    fp = fopen(".\\lab11\\no2\\std10.dat","rb");

    for(i=0;i<10;i++){
        fread(&std[i], sizeof(Student),1,fp);

        findTotalScore(&std[i]);
        avg = findAverage(std[i]);
        printf("\nAverage score = %.2f",avg);
        findLessThanTen(std[i]);
        printf("\n-----------------------");
    }

    fclose(fp);

    return 0;
}

void readStudentData(Student *pStd){
    int i;
    printf("Name : ");
    scanf("%s", pStd->name);

    printf("Surname : ");
    scanf("%s", pStd->surname);

    for(i=0;i<NO_SCORE;i++){
        printf("Score %d : ",i+1);
        scanf("%d",&pStd->score[i]);
    }
}

void findTotalScore(Student *pStd){
    int i;
    pStd->total = 0;

    printf("\n%s %s scores :",pStd->name,pStd->surname);

    for(i=0;i<NO_SCORE;i++){
        printf("%5d",pStd->score[i]);
        pStd->total += pStd->score[i];
    }

    printf("\nTotal = %.2f",pStd->total);
}

float findAverage(Student s){
    return s.total/NO_SCORE;
}

void findLessThanTen(Student s){
    int i,count=0;

    printf("\nScore < 10");

    for(i=0;i<NO_SCORE;i++){
        if(s.score[i] < 10){
            printf("\nTest %d = %d",i+1,s.score[i]);
            count++;
        }
    }

    if(count==0)
        printf(" -> None");
