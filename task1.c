#include<stdio.h>
#include<string.h>
float total_marks = 300; 

struct student{
    char name[30];
    int roll_number;
    float marks[3];
    float percentage;
    char grade[10];
};
void calculategrade(struct student *s){
    float p = s->percentage ;
    if(p >= 90) strcpy(s->grade ,"A+");
    else if(p >=80) strcpy(s->grade,"A");
    else if(p>= 70)strcpy(s->grade,"B+");
    else if(p>=60)strcpy(s->grade,"B");
    else if (p>=50)strcpy(s->grade,"C");
    else strcpy(s->grade,"D");


};

void input(struct student s[], int n){
    int i;
    printf("Enter the Information of the Students: \n");
    for(i=0 ; i<n ; i++){
        printf("Student %d\n", i+1);
        getchar();
        printf("Name: \t\n");
        fgets(s[i].name , 30 , stdin);
        printf("Roll number: \t\n");
        scanf("%d",&s[i].roll_number);

        float total =0; // this variable is made to store the total msrks 
        int j; // we have to store marks of three subjects so we made and array and we will use loop
        for(j=0 ; j<3 ; j++){
            do{
                printf("Enter the marks of subject %d:(0 -100): \n",j+1);
                scanf("%f",&s[i].marks[j]);

                if(s[i].marks[j] < 0 || s[i].marks[j] > 100){
                    printf("Invalid marks !, Enter again \n");
                }
                
            }while ( s[i].marks[j] < 0 || s[i].marks[j] > 100);
                total += s[i].marks[j];
        }
        s[i].percentage = total*100/(total_marks) ;
        calculategrade(&s[i]);

    }
}
void display(struct student s[], int n){
    int i;
    for(i=0; i<n ; i++){
        printf("Student %d: \n",i+1);
        printf("Name : %s \n",s[i].name);
        printf("Roll Number: %d\n",s[i].roll_number);
        printf("Marks: %.2f , %.2f , %.2f\n",s[i].marks[0],s[i].marks[1],s[i].marks[2]);
        printf("Percentage: %.2f\n",s[i].percentage);
        printf("Grade : %s\n",s[i].grade);
    }
}
void search(struct student s[], int n){
    int r;
    printf("Enter the roll Number of the student you want to search: \t");
    scanf("%d",&r);
    int i;
    for(i=0 ;i<n ; i++){
        if(s[i].roll_number == r){
            printf("Name : %s \n",s[i].name);
            printf("Roll Number: %d\n",s[i].roll_number);
            printf("Marks: %.2f , %.2f , %.2f\n",s[i].marks[0],s[i].marks[1],s[i].marks[2]);
            printf("Percentage: %.2f\n",s[i].percentage);
            printf("Grade : %s\n",s[i].grade);
            return;
    }
        }
        printf("Invalid Roll Number!");
 }
void sort(struct student s[], int n){
    struct student temp;
    int i, j;
    for(i = 0; i<n-1;i++){
        for(j=i+1 ;j<n ;j++){
            if(s[i].percentage > s[j].percentage){
                temp =s[i];
                s[i] = s[j];
                s[j] =temp;
                
            }
        }
        display(s,n);
    }

}

int main(){
    int n;
    printf("Enter the Number of Students: \n");
    scanf("%d",&n);
    struct student s[n];
    int choice;
    // input(s,n);
    // dispaly(s,n);
    // search(s,n);
    // sort(s,n);
    do
    {
    printf("Student Management: \n");
    printf("Enter 1: Add Student\n");
    printf("Enter 2: To display Student:\n");
    printf("Enter 3: To search by Id:\n");
    printf("Enter 4: To sort by percentage:\n");
    printf("Enter 5: Exit\n");
    scanf("%d",&choice);

    switch (choice)
    {
    case 1:
        input(s,n);
        break;
    case 2:
        display(s,n);
        break;
    case 3:
        search(s,n);
        break;
    case 4:
        sort(s,n);
        break;
    case 5: 
         printf("The Program is Exiting:");
         break;
    
    default:
    printf("Invalid choice:");
        break;
    }

    } while (choice != 5);
    return 0;
}