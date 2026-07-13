#include <stdio.h>
#include <string.h>

#define MAX_HABITS 50
#define MAX_NAME_LEN 50

char habits[MAX_HABITS][MAX_NAME_LEN];
int reqAmt[MAX_HABITS];
int compAmt[MAX_HABITS];
int habitDone[MAX_HABITS];
int habitCount = 0;
void saveToFile()
{
    FILE *fp = fopen("habitdata.txt", "w");
    if (fp == NULL) {
        printf("Error saving file!\n");
        return;
    }

    for (int i = 0; i < habitCount; i++)
    {
        fprintf(fp, "%s|%d|%d|%d\n",habits[i],reqAmt[i],compAmt[i],habitDone[i]);
    }
fclose(fp);
}

void loadFromFile()
 {
    FILE *fp = fopen("habitdata.txt", "r");
    if (fp == NULL)
        return;

    habitCount = 0;

    while (fscanf(fp, " %[^|]|%d|%d|%d\n",habits[habitCount],&reqAmt[habitCount],&compAmt[habitCount],&habitDone[habitCount]) != EOF)
    {
        habitCount++;
    }

    fclose(fp);
}

void addHabit()
{
    if (habitCount >= MAX_HABITS)
    {
        printf("Habit list is full!\n");
        return;
    }

    printf("Enter habit name: ");
    scanf(" %[^\n]", habits[habitCount]);

    printf("Enter minimum requirement (e.g. litres, steps, pages): ");
    scanf("%d", &reqAmt[habitCount]);

    compAmt[habitCount] = 0;
    habitDone[habitCount] = 0;

    habitCount++;
    saveToFile();

    printf("Habit added successfully!\n");
}

void viewHabits() {
    if (habitCount == 0) {
        printf("No habits added yet.\n");
        return;
    }

    printf("\nYour Habits:\n");
    for (int i = 0; i < habitCount; i++) {
        printf("%d. %s | Required: %d | Done: %d | Status: %s\n",
               i + 1,
               habits[i],
               reqAmt[i],
               compAmt[i],
               habitDone[i] ? "Completed" : "Not Done");
    }
}

void markHabit()
{
    int n, amt;

    viewHabits();
    if (habitCount == 0) return;

    printf("Enter habit number to add progress: ");
    scanf("%d", &n);

    if (n < 1 || n > habitCount) {
        printf("Invalid number!\n");
        return;
    }

    n--;
    if (habitDone[n]) {
        printf("Habit already completed!\n");
        return;
    }

    printf("Enter amount completed: ");
    scanf("%d", &amt);

    compAmt[n] += amt;

    if (compAmt[n] >= reqAmt[n]) {
        habitDone[n] = 1;
        printf("Congratulations! Habit marked as DONE.\n");
    } else {
        printf("Progress saved. Still need %d more.\n",
               reqAmt[n] - compAmt[n]);
    }

    saveToFile();
}

void deleteHabit()
{
    int n;
    viewHabits();
    if (habitCount == 0) return;

    printf("Enter habit number to delete: ");
    scanf("%d", &n);

    if (n < 1 || n > habitCount) {
        printf("Invalid number!\n");
        return;
    }

    n--;

    for (int i = n; i < habitCount - 1; i++) {
        strcpy(habits[i], habits[i + 1]);
        reqAmt[i] = reqAmt[i + 1];
        compAmt[i] = compAmt[i + 1];
        habitDone[i] = habitDone[i + 1];
    }

    habitCount--;
    saveToFile();

    printf("Habit deleted successfully!\n");
}

void weeklyAchievements()
{
    int done = 0;

    for (int i = 0; i < habitCount; i++) {
        if (habitDone[i]) done++;
    }

    printf("\nWeekly Achievements: %d/%d habits complete\n",
           done, habitCount);
}

int main()
{
    int choice;

    loadFromFile();

    while (1)
        {
        printf("\n==== Habit Tracker ====\n");
        printf("1. Add Habit\n");
        printf("2. View Habits\n");
        printf("3. Add Progress (Mark)\n");
        printf("4. Delete Habit\n");
        printf("5. Weekly Achievements\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: addHabit();
            break;
            case 2: viewHabits();
            break;
            case 3: markHabit();
            break;
            case 4: deleteHabit();
            break;
            case 5: weeklyAchievements();
            break;
            case 6: saveToFile();
            return 0;
            default: printf("Invalid choice!\n");
        }
    }
}






