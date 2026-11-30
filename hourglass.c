
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

#define MAX_SUBJECTS 8
#define DAYS 112
#define WEEKS 16
#define NAME_LENGTH 40
#define FILE_NAME "hourglass.dat"
#define TEMP_FILE "hourglass.tmp"
#define BACKUP_FILE "hourglass.bak"
#define DATA_VERSION 1u
#define DATA_MAGIC "HGLASS1"

/* Set when the user closes input (Ctrl+Z/Ctrl+D). */
static int inputEnded = 0;
static int preserveBackup = 0;

typedef struct {
    int subjectCount;
    char subjects[MAX_SUBJECTS][NAME_LENGTH];
    float weeklyGoal[MAX_SUBJECTS];
    float hours[DAYS][MAX_SUBJECTS];
} Tracker;

// Function declarations
void initializeTracker(Tracker *t);
void loadData(Tracker *t);
void saveData(Tracker *t);
void addStudyRecord(Tracker *t);
void editStudyRecord(Tracker *t);
void deleteStudyRecord(Tracker *t);
void manageSubjects(Tracker *t);
void dailySummary(Tracker *t);
void semesterSummary(Tracker *t);
void subjectRanking(Tracker *t);
void weeklySubjectBreakdown(Tracker *t);
void viewRecords(Tracker *t);
void weeklyTrend(Tracker *t);
void neglectedSubject(Tracker *t);
void studyStreak(Tracker *t);
void setGoals(Tracker *t);
void goalComparison(Tracker *t);
void productivityGraph(Tracker *t);
float getSubjectTotal(Tracker *t, int subject);
float getWeeklyTotal(Tracker *t, int week);
int hasStudied(Tracker *t, int day);
int readInteger(const char *message);
float readFloat(const char *message);
void displayMenu(void);

// Initialize tracker
void initializeTracker(Tracker *t) {
    int i, j;

    t->subjectCount = 0;

    for (i = 0; i < MAX_SUBJECTS; i++) {
        strcpy(t->subjects[i], "");
        t->weeklyGoal[i] = 0;

        for (j = 0; j < DAYS; j++) {
            t->hours[j][i] = 0;
        }
    }

    printf("\n====================================\n");
    printf("          HOURGLASS SETUP\n");
    printf("====================================\n");

    do {
        t->subjectCount =
            readInteger("Enter number of subjects (1-8): ");
        if (inputEnded) return;
        if (t->subjectCount < 1 || t->subjectCount > MAX_SUBJECTS) {
            printf("Please enter a value from 1 to 8.\n");
        }
    } while (t->subjectCount < 1 || t->subjectCount > MAX_SUBJECTS);

    for (i = 0; i < t->subjectCount && !inputEnded; i++) {
        int duplicate;
        do {
            size_t length;
            printf("\nSubject %d name: ", i + 1);

            if (fgets(t->subjects[i], NAME_LENGTH, stdin) == NULL) {
                inputEnded = 1;
                return;
            }

            length = strlen(t->subjects[i]);
            if (length > 0 && t->subjects[i][length - 1] != '\n' && !feof(stdin)) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) { }
                printf("Subject name is too long (maximum %d characters).\n", NAME_LENGTH - 1);
                t->subjects[i][0] = '\0';
                continue;
            }

            t->subjects[i][strcspn(t->subjects[i], "\n")] = '\0';
            duplicate = 0;
            if (t->subjects[i][0] == '\0') {
                printf("Subject name cannot be empty. Try again.\n");
            } else {
                for (int k = 0; k < i; k++) {
                    if (strcmp(t->subjects[k], t->subjects[i]) == 0) {
                        duplicate = 1;
                        printf("That subject is already registered.\n");
                        break;
                    }
                }
            }
        } while (t->subjects[i][0] == '\0' || duplicate);

        if (inputEnded) return;
        t->weeklyGoal[i] = readFloat("Weekly study goal (hours): ");
        if (inputEnded) return;
    }
}

// Versioned save-file header. The payload remains the Tracker structure.
typedef struct {
    char magic[8];
    unsigned int version;
    unsigned int payloadSize;
} DataHeader;

static int validTracker(const Tracker *t) {
    if (t->subjectCount < 1 || t->subjectCount > MAX_SUBJECTS) return 0;
    for (int i = 0; i < t->subjectCount; i++) {
        if (memchr(t->subjects[i], '\0', NAME_LENGTH) == NULL ||
            t->subjects[i][0] == '\0' || !isfinite(t->weeklyGoal[i]) ||
            t->weeklyGoal[i] < 0) return 0;
        for (int k = 0; k < i; k++)
            if (strcmp(t->subjects[i], t->subjects[k]) == 0) return 0;
    }
    for (int day = 0; day < DAYS; day++) {
        float dailyTotal = 0;
        for (int subject = 0; subject < t->subjectCount; subject++) {
            float value = t->hours[day][subject];
            if (!isfinite(value) || value < 0 || value > 24) return 0;
            dailyTotal += value;
        }
        if (dailyTotal > 24.001f) return 0;
    }
    return 1;
}

// Save to a temporary file first, then retain the previous file as a backup.
void saveData(Tracker *t) {
    FILE *file;
    DataHeader header = {{0}, DATA_VERSION, (unsigned int)sizeof(Tracker)};
    strcpy(header.magic, DATA_MAGIC);

    if (!validTracker(t)) {
        printf("\nError: tracker data failed validation; nothing was saved.\n");
        return;
    }

    file = fopen(TEMP_FILE, "wb");
    if (file == NULL) {
        printf("\nError creating temporary save file.\n");
        return;
    }
    int writeOk = fwrite(&header, sizeof(header), 1, file) == 1 &&
                  fwrite(t, sizeof(Tracker), 1, file) == 1;
    int closeOk = fclose(file) == 0;
    if (!writeOk || !closeOk) {
        printf("\nError writing save file.\n");
        remove(TEMP_FILE);
        return;
    }

    // Keep the previous valid save as a backup before replacing it.
    // If we recovered from that backup, preserve it during the first rewrite.
    if (!preserveBackup) {
        remove(BACKUP_FILE);
        errno = 0;
        if (rename(FILE_NAME, BACKUP_FILE) != 0 && errno != ENOENT) {
            printf("\nWarning: could not create backup; original save was not replaced.\n");
            remove(TEMP_FILE);
            return;
        }
    } else {
        remove(FILE_NAME);
    }
    if (rename(TEMP_FILE, FILE_NAME) != 0) {
        printf("\nError finalizing save. Attempting to restore backup.\n");
        rename(BACKUP_FILE, FILE_NAME);
        remove(TEMP_FILE);
        return;
    }
    preserveBackup = 0;
    printf("\nData successfully saved. Backup: %s\n", BACKUP_FILE);
}

// Read either the current versioned format or the previous raw-Tracker format.
static int readTrackerFile(const char *path, Tracker *result) {
    FILE *file = fopen(path, "rb");
    DataHeader header;
    Tracker temp;
    size_t firstRead;
    int valid = 0;
    if (file == NULL) return 0;

    firstRead = fread(&header, 1, sizeof(header), file);
    if (firstRead == sizeof(header) &&
        memcmp(header.magic, DATA_MAGIC, sizeof(header.magic)) == 0) {
        if (header.version == DATA_VERSION && header.payloadSize == sizeof(Tracker) &&
            fread(&temp, sizeof(Tracker), 1, file) == 1 && fgetc(file) == EOF)
            valid = validTracker(&temp);
    } else {
        rewind(file);
        if (fread(&temp, sizeof(Tracker), 1, file) == 1 && fgetc(file) == EOF)
            valid = validTracker(&temp);
    }
    fclose(file);
    if (valid) *result = temp;
    return valid;
}

// Load primary save; if damaged, try the last known-good backup.
void loadData(Tracker *t) {
    Tracker temp;
    if (readTrackerFile(FILE_NAME, &temp)) {
        *t = temp;
        printf("\nWelcome back to HOURGLASS!\nPrevious records loaded successfully.\n");
        return;
    }
    if (readTrackerFile(BACKUP_FILE, &temp)) {
        *t = temp;
        printf("\nThe main save file could not be read.\n");
        printf("Recovered your data from %s.\n", BACKUP_FILE);
        preserveBackup = 1;
        return;
    }
    FILE *probe = fopen(FILE_NAME, "rb");
    if (probe != NULL) {
        fclose(probe);
        printf("\nSaved data and backup are invalid or unsupported.\n");
        printf("The existing files have been left untouched.\n");
    }
    initializeTracker(t);
}

// Read integer input
int readInteger(const char *message) {
    char input[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            inputEnded = 1;
            return 0;
        }

        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Input is too long. Try again.\n");
            continue;
        }

        errno = 0;
        value = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r') {
            end++;
        }

        if (end != input && *end == '\0' &&
            errno != ERANGE &&
            value >= INT_MIN && value <= INT_MAX) {
            return (int)value;
        }

        printf("Invalid input. Enter a whole number.\n");
    }
}

// Read decimal input
float readFloat(const char *message) {
    char input[100];
    char *end;
    float value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            inputEnded = 1;
            return 0;
        }

        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Input is too long. Try again.\n");
            continue;
        }

        errno = 0;
        value = strtof(input, &end);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r') {
            end++;
        }

        if (end != input && *end == '\0' &&
            errno != ERANGE &&
            isfinite(value) && value >= 0) {
            return value;
        }

        printf("Invalid input. Enter a non-negative number.\n");
    }
}

// Display main menu
void displayMenu(void) {
    printf("\n========================================\n");
    printf("               HOURGLASS\n");
    printf("          Make Every Hour Count\n");
    printf("========================================\n");
    printf("[1] Add Study Record\n");
    printf("[2] View Study Records\n");
    printf("[3] Weekly Productivity Trend\n");
    printf("[4] Most Neglected Subject\n");
    printf("[5] Study Streaks\n");
    printf("[6] Set Weekly Study Goals\n");
    printf("[7] Goal vs Actual Hours\n");
    printf("[8] Productivity Graph\n");
    printf("[9] Save Data\n");
    printf("[10] Edit Study Record\n");
    printf("[11] Delete Study Record\n");
    printf("[12] Manage Subjects\n");
    printf("[13] Daily Summary\n");
    printf("[14] Semester Summary\n");
    printf("[15] Subject Productivity Ranking\n");
    printf("[16] Weekly Subject Breakdown\n");
    printf("[0] Save and Exit\n");
    printf("========================================\n");
}

// Add study record
void addStudyRecord(Tracker *t) {
    int day, subject;
    float hours;

    printf("\n========== ADD STUDY RECORD ==========\n");

    day = readInteger("Enter semester day (1-112): ");

    if (day < 1 || day > DAYS) {
        printf("Invalid day number!\n");
        return;
    }

    printf("\nAvailable Subjects:\n");

    for (int i = 0; i < t->subjectCount; i++) {
        printf("[%d] %s\n", i + 1, t->subjects[i]);
    }

    subject = readInteger("Select subject: ");

    if (subject < 1 || subject > t->subjectCount) {
        printf("Invalid subject selection!\n");
        return;
    }

    hours = readFloat("Enter hours studied: ");

    if (hours > 24) {
        printf("A day cannot contain more than 24 study hours.\n");
        return;
    }

    int index = day - 1;
    int subjectIndex = subject - 1;

    float dailyTotal = 0;

    for (int i = 0; i < t->subjectCount; i++) {
        dailyTotal += t->hours[index][i];
    }

    if (dailyTotal + hours > 24) {
        printf("Total recorded study hours for one day "
               "cannot exceed 24.\n");
        return;
    }

    t->hours[index][subjectIndex] += hours;

    printf("\nStudy record successfully added!\n");
    printf("%s: %.2f hours\n",
           t->subjects[subjectIndex], hours);
}

// View study records
void viewRecords(Tracker *t) {
    int found = 0;

    printf("\n========== STUDY RECORDS ==========\n");
    printf("%-12s %-25s %s\n", "Day", "Subject", "Hours");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        for (int j = 0; j < t->subjectCount; j++) {
            if (t->hours[i][j] > 0) {
                printf("%-12d %-25s %.2f\n",
                       i + 1,
                       t->subjects[j],
                       t->hours[i][j]);

                found = 1;
            }
        }
    }

    if (!found) {
        printf("No study records available yet.\n");
    }
}

// Calculate total hours per subject
float getSubjectTotal(Tracker *t, int subject) {
    float total = 0;

    for (int i = 0; i < DAYS; i++) {
        total += t->hours[i][subject];
    }

    return total;
}

// Calculate total hours per week
float getWeeklyTotal(Tracker *t, int week) {
    float total = 0;
    int start = week * 7;

    for (int i = start; i < start + 7; i++) {
        for (int j = 0; j < t->subjectCount; j++) {
            total += t->hours[i][j];
        }
    }

    return total;
}

// Weekly productivity trend
void weeklyTrend(Tracker *t) {
    printf("\n========== WEEKLY PRODUCTIVITY ==========\n");

    for (int i = 0; i < WEEKS; i++) {
        printf("Week %2d: %.2f hours\n",
               i + 1, getWeeklyTotal(t, i));
    }
}

// Identify the subject with the greatest unmet goal across completed weeks.
void neglectedSubject(Tracker *t) {
    int completedWeeks = readInteger("Enter number of completed weeks (0-16): ");
    if (inputEnded) return;
    if (completedWeeks < 0 || completedWeeks > WEEKS) {
        printf("Please enter a value from 0 to 16.\n");
        return;
    }
    if (completedWeeks == 0) {
        printf("No completed weeks to analyze yet.\n");
        return;
    }

    int mostBehind = -1;
    float greatestGap = -1.0f;
    printf("\n========== SUBJECT GOAL ANALYSIS ==========");
    for (int subject = 0; subject < t->subjectCount; subject++) {
        float unmet = 0.0f;
        float actualTotal = 0.0f;
        for (int week = 0; week < completedWeeks; week++) {
            float actual = 0.0f;
            int start = week * 7;
            for (int day = start; day < start + 7; day++)
                actual += t->hours[day][subject];
            actualTotal += actual;
            if (t->weeklyGoal[subject] > actual)
                unmet += t->weeklyGoal[subject] - actual;
        }
        printf("\n%-24s Actual: %7.2f hrs | Unmet goal: %7.2f hrs",
               t->subjects[subject], actualTotal, unmet);
        if (unmet > greatestGap) {
            greatestGap = unmet;
            mostBehind = subject;
        }
    }
    if (mostBehind >= 0) {
        printf("\n\nMost behind weekly goal: %s\n", t->subjects[mostBehind]);
        printf("Cumulative unmet goal across %d completed weeks: %.2f hours.\n",
               completedWeeks, greatestGap);
    }
}

// Check if student studied on a particular day
int hasStudied(Tracker *t, int day) {
    for (int i = 0; i < t->subjectCount; i++) {
        if (t->hours[day][i] > 0) {
            return 1;
        }
    }

    return 0;
}

// Calculate study streaks
void studyStreak(Tracker *t) {
    int current = 0;
    int longest = 0;
    int temporary = 0;
    int lastDay = -1;

    for (int i = 0; i < DAYS; i++) {
        if (hasStudied(t, i)) {
            temporary++;
            lastDay = i;

            if (temporary > longest) {
                longest = temporary;
            }
        } else {
            temporary = 0;
        }
    }

    if (lastDay != -1) {
        for (int i = lastDay; i >= 0; i--) {
            if (hasStudied(t, i)) {
                current++;
            } else {
                break;
            }
        }
    }

    printf("\n========== STUDY STREAKS ==========\n");
    printf("Longest study streak: %d days\n", longest);
    printf("Current streak ending on last recorded day: %d days\n",
           current);

    if (longest >= 7) {
        printf("Excellent consistency! Keep it up!\n");
    } else {
        printf("Keep building your study habits!\n");
    }
}

// Set weekly study goals
void setGoals(Tracker *t) {
    printf("\n========== SET STUDY GOALS ==========\n");

    for (int i = 0; i < t->subjectCount; i++) {
        printf("\n%s\n", t->subjects[i]);

        printf("Current weekly goal: %.2f hours\n",
               t->weeklyGoal[i]);

        t->weeklyGoal[i] =
            readFloat("New weekly goal: ");
    }

    printf("\nStudy goals successfully updated!\n");
}

// Compare goal and actual hours
void goalComparison(Tracker *t) {
    int week;

    printf("\n========== GOAL VS ACTUAL ==========\n");

    week = readInteger("Enter week number (1-16): ");

    if (week < 1 || week > WEEKS) {
        printf("Invalid week number!\n");
        return;
    }

    printf("\nWeek %d Report\n", week);
    printf("%-22s %-12s %-12s %s\n",
           "Subject", "Goal", "Actual", "Status");
    printf("-------------------------------------------------------\n");

    for (int i = 0; i < t->subjectCount; i++) {
        float actual = 0;
        int start = (week - 1) * 7;

        for (int j = start; j < start + 7; j++) {
            actual += t->hours[j][i];
        }

        printf("%-22s %-12.2f %-12.2f %s\n",
               t->subjects[i],
               t->weeklyGoal[i],
               actual,
               actual >= t->weeklyGoal[i]
                   ? "ACHIEVED" : "NOT YET");
    }
}

// Display productivity graph
void productivityGraph(Tracker *t) {
    float totals[WEEKS];
    float maximum = 0;

    printf("\n========== PRODUCTIVITY GRAPH ==========\n");

    for (int i = 0; i < WEEKS; i++) {
        totals[i] = getWeeklyTotal(t, i);

        if (totals[i] > maximum) {
            maximum = totals[i];
        }
    }

    if (maximum == 0) {
        printf("No data available to generate graph.\n");
        return;
    }

    printf("\nWeekly Study Hours\n\n");

    for (int i = 0; i < WEEKS; i++) {
        int bars = (int)((totals[i] / maximum) * 40);

        printf("W%02d | ", i + 1);

        for (int j = 0; j < bars; j++) {
            printf("#");
        }

        printf(" %.2f hrs\n", totals[i]);
    }

    printf("\nEach # represents a proportional amount of study time.\n");
}

// Select and validate a subject index (1-based input).
static int chooseSubject(Tracker *t, const char *prompt) {
    printf("\nAvailable Subjects:\n");
    for (int i = 0; i < t->subjectCount; i++)
        printf("[%d] %s\n", i + 1, t->subjects[i]);
    int selected = readInteger(prompt);
    if (inputEnded) return -1;
    if (selected < 1 || selected > t->subjectCount) {
        printf("Invalid subject selection.\n");
        return -1;
    }
    return selected - 1;
}

void editStudyRecord(Tracker *t) {
    int day = readInteger("Enter semester day to edit (1-112): ");
    if (inputEnded) return;
    if (day < 1 || day > DAYS) { printf("Invalid day.\n"); return; }
    int subject = chooseSubject(t, "Select subject: ");
    if (subject < 0) return;
    float oldValue = t->hours[day - 1][subject];
    if (oldValue <= 0) { printf("No record exists for that day and subject.\n"); return; }
    printf("Current record: %.2f hours\n", oldValue);
    float replacement = readFloat("Enter corrected hours (0 to clear): ");
    if (inputEnded) return;
    float otherHours = 0;
    for (int i = 0; i < t->subjectCount; i++)
        if (i != subject) otherHours += t->hours[day - 1][i];
    if (replacement > 24 || otherHours + replacement > 24) {
        printf("Correction rejected: daily total cannot exceed 24 hours.\n");
        return;
    }
    t->hours[day - 1][subject] = replacement;
    printf("Study record updated.\n");
}

void deleteStudyRecord(Tracker *t) {
    int day = readInteger("Enter semester day to delete (1-112): ");
    if (inputEnded) return;
    if (day < 1 || day > DAYS) { printf("Invalid day.\n"); return; }
    int subject = chooseSubject(t, "Select subject: ");
    if (subject < 0) return;
    if (t->hours[day - 1][subject] <= 0) {
        printf("No record exists for that day and subject.\n");
        return;
    }
    printf("Deleted %.2f hours for %s on day %d.\n",
           t->hours[day - 1][subject], t->subjects[subject], day);
    t->hours[day - 1][subject] = 0;
}

void manageSubjects(Tracker *t) {
    int action = readInteger("\nSubject Management\n[1] Add [2] Rename [3] Remove [0] Back\nChoose: ");
    if (inputEnded || action == 0) return;
    if (action == 1) {
        if (t->subjectCount >= MAX_SUBJECTS) { printf("Maximum of %d subjects reached.\n", MAX_SUBJECTS); return; }
        char name[NAME_LENGTH];
        printf("Enter new subject name (max %d characters): ", NAME_LENGTH - 1);
        if (!fgets(name, sizeof(name), stdin)) { inputEnded = 1; return; }
        size_t len = strlen(name);
        if (len && name[len - 1] == '\n') name[--len] = '\0';
        else if (!feof(stdin)) { int ch; while ((ch = getchar()) != '\n' && ch != EOF) {} printf("Name too long.\n"); return; }
        if (len == 0) { printf("Subject name cannot be empty.\n"); return; }
        for (int i = 0; i < t->subjectCount; i++)
            if (strcmp(name, t->subjects[i]) == 0) { printf("Subject already exists.\n"); return; }
        t->weeklyGoal[t->subjectCount] = readFloat("Weekly study goal (hours): ");
        if (inputEnded) return;
        strcpy(t->subjects[t->subjectCount], name);
        for (int day = 0; day < DAYS; day++) t->hours[day][t->subjectCount] = 0;
        t->subjectCount++;
        printf("Subject added.\n");
    } else if (action == 2) {
        int subject = chooseSubject(t, "Select subject to rename: ");
        if (subject < 0) return;
        char name[NAME_LENGTH];
        printf("Enter new name: ");
        if (!fgets(name, sizeof(name), stdin)) { inputEnded = 1; return; }
        size_t len = strlen(name);
        if (len && name[len - 1] == '\n') name[--len] = '\0';
        else if (!feof(stdin)) { int ch; while ((ch = getchar()) != '\n' && ch != EOF) {} printf("Name too long.\n"); return; }
        if (!len) { printf("Name cannot be empty.\n"); return; }
        for (int i = 0; i < t->subjectCount; i++)
            if (i != subject && strcmp(name, t->subjects[i]) == 0) { printf("Subject already exists.\n"); return; }
        strcpy(t->subjects[subject], name);
        printf("Subject renamed. Existing records were preserved.\n");
    } else if (action == 3) {
        if (t->subjectCount <= 1) { printf("At least one subject must remain.\n"); return; }
        int subject = chooseSubject(t, "Select subject to remove: ");
        if (subject < 0) return;
        printf("Removing %s will also remove its recorded hours and goal.\n", t->subjects[subject]);
        int confirm = readInteger("Confirm removal? [1] Yes [0] No: ");
        if (inputEnded || confirm != 1) { printf("Removal cancelled.\n"); return; }
        for (int i = subject; i < t->subjectCount - 1; i++) {
            strcpy(t->subjects[i], t->subjects[i + 1]);
            t->weeklyGoal[i] = t->weeklyGoal[i + 1];
            for (int day = 0; day < DAYS; day++) t->hours[day][i] = t->hours[day][i + 1];
        }
        t->subjectCount--;
        t->subjects[t->subjectCount][0] = '\0';
        t->weeklyGoal[t->subjectCount] = 0;
        for (int day = 0; day < DAYS; day++) t->hours[day][t->subjectCount] = 0;
        printf("Subject and its records removed.\n");
    } else printf("Invalid subject-management option.\n");
}

void dailySummary(Tracker *t) {
    int day = readInteger("Enter semester day (1-112): ");
    if (inputEnded) return;
    if (day < 1 || day > DAYS) { printf("Invalid day.\n"); return; }
    float total = 0;
    printf("\n========== DAY %d SUMMARY ==========\n", day);
    for (int i = 0; i < t->subjectCount; i++) {
        printf("%-25s %7.2f hours\n", t->subjects[i], t->hours[day - 1][i]);
        total += t->hours[day - 1][i];
    }
    printf("------------------------------------\nTotal: %.2f hours\n", total);
}

void semesterSummary(Tracker *t) {
    float total = 0;
    int activeDays = 0;
    printf("\n========== SEMESTER SUMMARY ==========\n");
    for (int i = 0; i < t->subjectCount; i++) {
        float subjectTotal = getSubjectTotal(t, i);
        printf("%-25s %8.2f hours\n", t->subjects[i], subjectTotal);
        total += subjectTotal;
    }
    for (int day = 0; day < DAYS; day++) if (hasStudied(t, day)) activeDays++;
    printf("--------------------------------------\nTotal study hours: %.2f\n", total);
    printf("Days with recorded study: %d / %d\n", activeDays, DAYS);
    printf("Average per semester day: %.2f hours\n", total / DAYS);
    printf("Average per active day: %.2f hours\n", activeDays ? total / (float)activeDays : 0.0f);
    printf("Average per week: %.2f hours\n", total / WEEKS);
}

void subjectRanking(Tracker *t) {
    int order[MAX_SUBJECTS];
    float totals[MAX_SUBJECTS];
    for (int i = 0; i < t->subjectCount; i++) { order[i] = i; totals[i] = getSubjectTotal(t, i); }
    for (int i = 0; i < t->subjectCount - 1; i++)
        for (int j = i + 1; j < t->subjectCount; j++)
            if (totals[order[j]] > totals[order[i]]) { int tmp = order[i]; order[i] = order[j]; order[j] = tmp; }
    printf("\n========== SUBJECT PRODUCTIVITY RANKING ==========\n");
    printf("%-5s %-25s %-12s %-12s %s\n", "Rank", "Subject", "Actual", "Target", "Goal progress");
    for (int rank = 0; rank < t->subjectCount; rank++) {
        int i = order[rank];
        float target = t->weeklyGoal[i] * WEEKS;
        float progress = target > 0 ? totals[i] / target * 100.0f : 0.0f;
        printf("%-5d %-25s %-12.2f %-12.2f ", rank + 1, t->subjects[i], totals[i], target);
        if (target <= 0) printf("No goal set\n");
        else printf("%.1f%%\n", progress);
    }
    printf("Ranking is based on total recorded hours, not academic performance.\n");
}

void weeklySubjectBreakdown(Tracker *t) {
    int week = readInteger("Enter week number (1-16): ");
    if (inputEnded) return;
    if (week < 1 || week > WEEKS) { printf("Invalid week.\n"); return; }
    printf("\n========== WEEK %d SUBJECT BREAKDOWN ==========\n", week);
    float total = 0;
    int start = (week - 1) * 7;
    for (int subject = 0; subject < t->subjectCount; subject++) {
        float actual = 0;
        for (int day = start; day < start + 7; day++) actual += t->hours[day][subject];
        total += actual;
        printf("%-25s Actual: %7.2f | Goal: %7.2f | %s\n",
               t->subjects[subject], actual, t->weeklyGoal[subject],
               actual >= t->weeklyGoal[subject] ? "ACHIEVED" : "NOT YET");
    }
    printf("Total study hours this week: %.2f\n", total);
}

// Main function
int main(void) {
    Tracker tracker;
    int choice;

    loadData(&tracker);
    if (inputEnded) {
        printf("\nSetup cancelled because no more input was available.\n");
        return 0;
    }

    do {
        displayMenu();

        choice = readInteger("Enter your choice: ");
        if (inputEnded) {
            printf("\nInput closed. Saving and exiting HOURGLASS.\n");
            saveData(&tracker);
            break;
        }

        switch (choice) {
            case 1:
                addStudyRecord(&tracker);
                break;

            case 2:
                viewRecords(&tracker);
                break;

            case 3:
                weeklyTrend(&tracker);
                break;

            case 4:
                neglectedSubject(&tracker);
                break;

            case 5:
                studyStreak(&tracker);
                break;

            case 6:
                setGoals(&tracker);
                break;

            case 7:
                goalComparison(&tracker);
                break;

            case 8:
                productivityGraph(&tracker);
                break;

            case 9:
                saveData(&tracker);
                break;
            case 10:
                editStudyRecord(&tracker);
                break;
            case 11:
                deleteStudyRecord(&tracker);
                break;
            case 12:
                manageSubjects(&tracker);
                break;
            case 13:
                dailySummary(&tracker);
                break;
            case 14:
                semesterSummary(&tracker);
                break;
            case 15:
                subjectRanking(&tracker);
                break;
            case 16:
                weeklySubjectBreakdown(&tracker);
                break;

            case 0:
                saveData(&tracker);
                printf("\nThank you for using HOURGLASS!\n");
                printf("Make Every Hour Count!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
