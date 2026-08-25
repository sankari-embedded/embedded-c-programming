#include <stdio.h>
#include <string.h>

struct student
{
    int id;
    char name[20];
    char depart[20];
    float mark;
};

void addstudent();
void viewstudent();
void searchstudent();
void delstudent();

int main()
{
    int choice;

    while (1)
    {
        printf("\n1. Add Student\n");
        printf("2. View Student\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addstudent();
                break;

            case 2:
                viewstudent();
                break;

            case 3:
                searchstudent();
                break;

            case 4:
                delstudent();
                break;

            case 5:
                printf("Program exited.\n");
                return 0;

            default:
                printf("Invalid operation!\n");
        }
    }

    return 0;
}

void addstudent()
{
    struct student s[3];
    FILE *fp;

    for (int i = 0; i < 3; i++)
    {
        printf("Enter Id: ");
        scanf("%d", &s[i].id);

        printf("Enter Name: ");
        scanf("%s", s[i].name);

        printf("Enter Department: ");
        scanf("%s", s[i].depart);

        printf("Enter Mark: ");
        scanf("%f", &s[i].mark);
    }

    fp = fopen("struct1.txt", "a");

    if (fp == NULL)
    {
        printf("File cannot be opened!\n");
        return;
    }

    for (int i = 0; i < 3; i++)
    {
        fprintf(fp, "%d %s %s %.2f\n",
                s[i].id,
                s[i].name,
                s[i].depart,
                s[i].mark);
    }

    fclose(fp);

    printf("\nStudent added successfully!\n");
}

void viewstudent()
{
    struct student s;
    FILE *fp;

    fp = fopen("struct1.txt", "r");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("\nID\tName\tDepartment\tMark\n");

    while (fscanf(fp, "%d %s %s %f",
                  &s.id, s.name, s.depart, &s.mark) == 4)
    {
        printf("%d\t%s\t%s\t\t%.2f\n",
               s.id, s.name, s.depart, s.mark);
    }

    fclose(fp);
}

void searchstudent()
{
    struct student s;
    FILE *fp;
    int id;
    int found = 0;

    fp = fopen("struct1.txt", "r");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %s %f",
                  &s.id, s.name, s.depart, &s.mark) == 4)
    {
        if (s.id == id)
        {
            printf("\nStudent Found!\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Depart: %s\n", s.depart);
            printf("Mark: %.2f\n", s.mark);

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("Student not found!\n");
    }

    fclose(fp);
}

void delstudent()
{
    struct student s;
    FILE *fp;
    FILE *dp;
    int id;
    int found = 0;

    fp = fopen("struct1.txt", "r");
    dp = fopen("struct3.txt", "w");

    if (fp == NULL || dp == NULL)
    {
        printf("File cannot be opened!\n");
        return;
    }

    printf("Enter ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %s %f",
                  &s.id, s.name, s.depart, &s.mark) == 4)
    {
        if (s.id == id)
        {
            found = 1;
        }
        else
        {
            fprintf(dp, "%d %s %s %.2f\n",
                    s.id, s.name, s.depart, s.mark);
        }
    }

    fclose(fp);
    fclose(dp);

    remove("struct1.txt");
    rename("struct3.txt","struct1.txt");

    if (found)
        printf("Student deleted successfully!\n");
    else
        printf("Student not found!\n");
}