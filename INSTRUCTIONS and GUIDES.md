
# HOURGLASS: A Student Study Habit and Productivity Tracking System

**Tagline:** Make Every Hour Count.

## 1. About the Program

HOURGLASS is a console-based study habit and productivity tracking system developed using the C programming language. It is designed to help students monitor their study hours, set weekly study goals, track their productivity, and evaluate their study habits throughout a 16-week semester.

The program allows students to record their daily study hours for different subjects and provides summaries and visual representations of their progress.

## 2. Purpose of the Program

The main purpose of HOURGLASS is to help students become more aware of how they spend their study time. By tracking study hours and comparing actual performance with weekly goals, students can identify subjects that need more attention and develop better study habits.

## 3. Main Features

### 3.1 Add Study Record
Allows the user to record the number of hours spent studying a particular subject on a specific day.

- Accepts a semester day from 1 to 112.
- Allows the user to select a registered subject.
- Accepts the number of hours studied.
- Prevents the total recorded study hours for one day from exceeding 24 hours.

### 3.2 View Study Records
Displays the recorded study hours for each subject throughout the semester.

- Shows the days with recorded study sessions.
- Displays the corresponding subjects and study hours.
- Helps users review their study activity.

### 3.3 Weekly Productivity Trend
Calculates and displays the total study hours for each week.

- Divides the 112-day semester into 16 weeks.
- Adds the recorded study hours for each week.
- Helps users observe changes in their weekly productivity.

### 3.4 Most Neglected Subject
Identifies the subject with the lowest accumulated study hours throughout the semester.

- Calculates the total study hours for every subject.
- Compares the accumulated hours.
- Displays the subject with the lowest total.

### 3.5 Study Streaks
Tracks consecutive days with recorded study sessions.

- Calculates the longest study streak.
- Calculates the current streak based on the latest recorded semester day.
- Helps users monitor consistency in their study habits.

### 3.6 Set Weekly Study Goals
Allows users to set or update their weekly study-hour goals for each subject.

- Accepts a target number of hours for every subject.
- Stores the goals for comparison with actual study hours.
- The same subject goal is used for each week.

### 3.7 Goal vs. Actual Hours
Compares the user's actual study hours with their weekly goals.

- Allows the user to select a week.
- Displays the actual hours studied per subject.
- Compares actual hours with the corresponding weekly goal.
- Indicates whether the goal was achieved.

### 3.8 Productivity Graph
Displays a simple ASCII bar graph representing weekly study hours.

- Uses `#` symbols to represent study hours.
- Makes weekly productivity easier to visualize.
- Allows users to compare their study activity across weeks.

### 3.9 Save Data
Saves the user's study records and settings into a binary file named `hourglass.dat`.

- Preserves the user's data when the program closes.
- Allows previously saved data to be loaded when the program starts.
- Prevents users from having to enter their information again every time they run the program.

### 3.10 Save and Exit
Saves the current data and terminates the program safely.

## 4. How the Program Works

### Step 1: Start the Program
When the program starts, it checks whether a saved data file named `hourglass.dat` exists.

- If the file exists and contains valid data, the program loads the saved information.
- If no valid saved data is available, the program initializes a new tracker.

### Step 2: Initial Setup
For a new tracker, the user is asked to:

1. Enter the number of subjects.
2. Enter the name of each subject.
3. Set the weekly study-hour goal for each subject.

The program supports a maximum of eight subjects.

### Step 3: Main Menu
After initialization or loading saved data, the program displays the main menu.

The user can select a feature by entering its corresponding number.

### Step 4: Perform an Operation
The program executes the function associated with the selected menu option.

For example:
- Selecting `1` opens the Add Study Record feature.
- Selecting `3` displays the Weekly Productivity Trend.
- Selecting `5` calculates Study Streaks.
- Selecting `8` displays the Productivity Graph.

After completing an operation, the program returns to the main menu.

### Step 5: Save and Exit
When the user selects `0`, the program saves the current data and exits.


## 5. Main Menu Options and Their Functions

The HOURGLASS main menu contains ten options. Each option provides a specific function for managing and analyzing the user's study habits.

### Option 1: Add Study Record

**Purpose:** Records the number of hours the user spends studying a particular subject.

**How it works:**
1. The user enters the semester day (1–112).
2. The user selects a registered subject.
3. The user enters the number of hours spent studying.
4. The program validates the input and saves the record in the tracker.

**Example:** If the user studies Mathematics for 2 hours on Day 1, the program records 2 hours under Mathematics for that day.

**Expected result:** The study record is added and can be viewed or included in productivity calculations.

### Option 2: View Study Records

**Purpose:** Displays the study records entered by the user.

**How it works:**
1. The program checks all 112 semester days.
2. It checks the recorded hours for every registered subject.
3. It displays the days and subjects with recorded study sessions.

**Example:**
- Day 1 – Mathematics: 2 hours
- Day 2 – Computer Science: 3 hours
- Day 3 – English: 1.5 hours

**Expected result:** The user can review their recorded study activities throughout the semester.

### Option 3: Weekly Productivity Trend

**Purpose:** Displays the total number of study hours accumulated each week.

**How it works:**
1. The program divides the 112-day semester into 16 weeks.
2. It calculates the total study hours recorded during each week.
3. It displays the weekly totals.

**Example:**
- Week 1 – 15 hours
- Week 2 – 18 hours
- Week 3 – 12 hours

**Expected result:** The user can identify which weeks had higher or lower study activity.

### Option 4: Most Neglected Subject

**Purpose:** Identifies the subject with the lowest accumulated study hours.

**How it works:**
1. The program calculates the total study hours for each subject.
2. It compares the accumulated hours.
3. It identifies and displays the subject with the lowest total.

**Example:**
- Mathematics – 30 hours
- English – 20 hours
- Computer Science – 45 hours

**Expected result:** English is identified as the most neglected subject because it has the lowest accumulated study hours.

### Option 5: Study Streaks

**Purpose:** Measures the user's consistency in recording study sessions.

**How it works:**
1. The program checks the semester days with recorded study hours.
2. It identifies consecutive days with study records.
3. It calculates the longest study streak.
4. It calculates the current streak based on the latest recorded semester day.

**Example:** If the user has study records on Days 1, 2, 3, and 5, the longest streak is 3 consecutive days.

**Expected result:** The user can see their longest streak and current streak.

### Option 6: Set Weekly Study Goals

**Purpose:** Allows the user to establish or update the target number of study hours for each subject per week.

**How it works:**
1. The program displays the registered subjects.
2. The user enters a weekly study-hour goal for each subject.
3. The program updates and stores the goals.

**Example:**
- Mathematics – 5 hours per week
- English – 3 hours per week
- Computer Science – 6 hours per week

**Expected result:** The updated goals will be used when comparing actual study hours with weekly targets.

**Note:** The same goal for each subject is used across all 16 weeks unless the user updates it.

### Option 7: Goal vs. Actual Hours

**Purpose:** Compares the user's actual study hours with their weekly study goals.

**How it works:**
1. The user selects a week.
2. The program calculates the actual study hours for each subject during that week.
3. It compares the actual hours with the corresponding weekly goal.
4. It displays whether the user achieved the goal.

**Example:**

| Subject | Weekly Goal | Actual Hours | Status |
|---|---:|---:|---|
| Mathematics | 5 hours | 6 hours | ACHIEVED |
| English | 3 hours | 2 hours | NOT YET |
| Computer Science | 6 hours | 6 hours | ACHIEVED |

**Expected result:** The user can determine which subject goals were achieved and which still need attention.

### Option 8: Productivity Graph

**Purpose:** Provides a visual representation of the user's weekly study hours using an ASCII bar graph.

**How it works:**
1. The program calculates the total study hours for each week.
2. It converts the weekly totals into proportional bar lengths.
3. It displays the results using `#` symbols.

**Example:**

```text
WEEKLY PRODUCTIVITY GRAPH

Week 1  ########## 
Week 2  ###############
Week 3  #######
Week 4  ####################
```

**Expected result:** The user can easily compare weekly productivity through a simple text-based graph.

### Option 9: Save Data

**Purpose:** Saves the current tracker information so it can be accessed the next time the program runs.

**How it works:**
1. The program opens the `hourglass.dat` file.
2. It writes the current tracker information into the file.
3. It closes the file after saving.

**Expected result:** The user's subjects, weekly goals, and study records are preserved.

### Option 0: Save and Exit

**Purpose:** Saves all current tracker information and terminates the program.

**How it works:**
1. The program saves the current data.
2. It completes the saving process.
3. It exits the application.

**Expected result:** The program closes while preserving the user's saved information.

---


## 6. Important Program Information

- **Programming Language:** C
- **Program Type:** Console-based application
- **Tracking Period:** 16 weeks
- **Total Tracking Days:** 112 days
- **Maximum Subjects:** 8
- **Maximum Recorded Hours Per Subject Per Day:** 24 hours
- **Data Storage:** Binary file (`hourglass.dat`)

## 7. Programming Concepts Used

HOURGLASS demonstrates several fundamental programming concepts in C.

| Programming Concept | Application in the Program |
|---|---|
| Variables and Data Types | Store study hours, days, goals, and menu selections. |
| Selection Statements | Handle menu choices and validate user input using `if`, `else`, and `switch`. |
| Repetition Statements | Use loops to process subjects, days, weeks, and menu operations. |
| Arrays | Store subject names, weekly goals, and daily study records. |
| Strings | Store and process subject names. |
| Pointers | Pass data to functions and manipulate tracker information. |
| Structures | Organize related study information using the `Tracker` structure. |
| User-Defined Functions | Divide the program into smaller and reusable operations. |
| File Handling | Save and load tracker information using file operations. |

## 8. Data Organization

The program uses a structure named `Tracker` to organize the user's information.

It contains:

- `subjectCount` - Stores the number of registered subjects.
- `subjects` - Stores the names of the subjects.
- `weeklyGoal` - Stores the weekly study-hour goal for each subject.
- `hours` - Stores the daily study hours for every subject throughout the 112-day semester.

The daily study records are organized using a two-dimensional array.

The first dimension represents the semester day, while the second dimension represents the subject.

## 9. Compilation and Execution

### Requirements
- A C compiler such as GCC.
- Visual Studio Code or another code editor.
- A terminal or command prompt.

### Compile the Program

Open the terminal in the folder containing `hourglass.c` and execute:

```bash
gcc -std=c11 -Wall -Wextra hourglass.c -o hourglass.exe
```

### Run the Program

In PowerShell, execute:

```powershell
.\hourglass.exe
```

If compilation is successful, the program will run in the terminal.

## 10. File Structure

The project can be organized as follows:

```text
HOURGLASS/
│
├── hourglass.c
├── README.md
├── HOURGLASS_GUIDE.md
├── .gitignore
└── hourglass.dat
```

**Note:** The `hourglass.dat` file is generated automatically when the program saves data. It does not need to be created manually.

## 11. Limitations

- The program supports a maximum of eight subjects.
- The tracking period is limited to 112 days or 16 weeks.
- Weekly study goals are assigned per subject and remain the same across all weeks unless updated.
- Study streaks are based on recorded semester days rather than actual calendar dates.
- The program uses a console interface and does not have a graphical user interface.
- The program stores data locally in a binary file.

## 12. Conclusion

HOURGLASS provides students with a simple way to monitor their study habits and productivity. Through daily study records, weekly goals, productivity summaries, study streaks, and graphical representations, students can better understand their study patterns and identify areas that need improvement.

By making study time measurable and organized, HOURGLASS encourages students to become more consistent, responsible, and productive in their academic activities.

**HOURGLASS — Make Every Hour Count.**

# HOURGLASS: A Student Study Habit and Productivity Tracking System

**Tagline:** Make Every Hour Count.

## 1. About the Program

HOURGLASS is a console-based study habit and productivity tracking system developed using the C programming language. It is designed to help students monitor their study hours, set weekly study goals, track their consistency, and evaluate their study habits throughout a 16-week semester.

The program allows users to record study hours for different subjects on specific semester days. It also provides productivity trends, goal comparisons, summaries, rankings, and text-based graphs to help users understand their study patterns.

## 2. Purpose of the Program

The main purpose of HOURGLASS is to help students become more aware of how they use their study time. By recording study sessions and comparing actual hours with weekly goals, users can identify subjects that may need more attention and make informed adjustments to their study routines.

## 3. Main Features

### 3.1 Add Study Record
Allows the user to record the number of hours spent studying a particular subject on a specific semester day.

- Accepts a semester day from 1 to 112.
- Allows the user to select a registered subject.
- Accepts the number of hours studied.
- Adds the entered hours to an existing record for the same day and subject.
- Prevents the combined recorded study hours for one day from exceeding 24 hours.

### 3.2 View Study Records
Displays all study records currently stored in the tracker.

- Shows the semester day, subject, and recorded hours.
- Displays only entries with recorded study time.
- Helps users review their study activity throughout the semester.

### 3.3 Weekly Productivity Trend
Calculates and displays the total study hours recorded for each week.

- Divides the 112-day semester into 16 weeks.
- Adds the recorded hours across all subjects for each week.
- Helps users observe changes in their weekly study activity.

### 3.4 Most Neglected Subject
Identifies the subject with the greatest cumulative shortfall from its weekly study goal across the completed weeks specified by the user.

- Asks the user to enter the number of completed weeks, from 0 to 16.
- Compares each subject's actual hours with its weekly goal for each completed week.
- Adds the weekly shortfalls for each subject.
- Displays the subject with the largest cumulative unmet goal.

### 3.5 Study Streaks
Tracks consecutive semester days with recorded study sessions.

- Calculates the longest sequence of consecutive days with study records.
- Calculates the latest recorded streak ending on the last semester day that contains a study record.
- Helps users monitor consistency in recording study sessions.

**Note:** The streak is based on semester day numbers in the tracker, not the current calendar date. The latest recorded streak is not a live calendar-day streak.

### 3.6 Set Weekly Study Goals
Allows users to set or update the weekly study-hour goal for every registered subject.

- Displays each registered subject and its current weekly goal.
- Accepts a new weekly target for each subject.
- Stores the goals for comparison with actual study hours.
- Applies the same goal to each of the 16 weeks unless the user changes it.

### 3.7 Goal vs. Actual Hours
Compares the actual study hours recorded for each subject with its weekly goal.

- Allows the user to select a week from 1 to 16.
- Calculates the actual hours for each subject during that week.
- Displays the weekly goal, actual hours, and achievement status.
- Indicates whether each subject's weekly goal was achieved.

### 3.8 Productivity Graph
Displays a text-based bar graph representing the total study hours recorded each week.

- Calculates the total study hours for each of the 16 weeks.
- Uses `#` symbols to create proportional bars.
- Displays the total hours beside each weekly bar.
- Helps users compare their weekly study activity visually.

### 3.9 Save Data
Saves the user's subjects, weekly goals, and study records to a local binary file named `hourglass.dat`.

- Uses a temporary file while preparing a new save.
- Keeps a previous known-good save in `hourglass.bak` when possible.
- Uses the backup to recover data if the main save cannot be read.
- Can read the earlier unversioned tracker file format.

### 3.10 Edit Study Record
Allows users to correct an existing study record.

- Asks for the semester day and subject to be edited.
- Displays the current recorded hours.
- Accepts a replacement number of hours.
- Accepts `0` to clear the selected record.
- Rejects a correction if the combined study hours for that day would exceed 24 hours.

### 3.11 Delete Study Record
Allows users to remove an existing study record.

- Asks for the semester day and subject.
- Displays the number of hours being removed.
- Sets the selected record to zero.
- Does not affect records for other subjects or days.

### 3.12 Manage Subjects
Allows users to add, rename, or remove registered subjects.

- **Add:** Registers a new subject and asks for its weekly study goal.
- **Rename:** Changes a subject's name while preserving its existing study records and goal.
- **Remove:** Removes a selected subject after confirmation, including its recorded hours and weekly goal.
- Supports a maximum of eight subjects.
- Requires at least one subject to remain registered.

### 3.13 Daily Summary
Displays the study hours recorded for every subject on a selected semester day.

- Accepts a semester day from 1 to 112.
- Displays each subject and its recorded hours for that day.
- Calculates the total study hours recorded for the selected day.

### 3.14 Semester Summary
Provides an overview of the user's recorded study activity across the full semester.

- Displays the total recorded hours for each subject.
- Calculates the total study hours for the semester.
- Counts the number of days with recorded study sessions.
- Displays the average study hours per semester day, per active day, and per week.

### 3.15 Subject Productivity Ranking
Ranks registered subjects according to their total recorded study hours.

- Displays each subject's rank and total recorded hours.
- Calculates the full-semester target by multiplying the weekly goal by 16 weeks.
- Displays progress toward that full-semester target.

**Note:** This ranking compares recorded study time and goal progress. It does not measure grades, academic performance, or mastery of a subject.

### 3.16 Weekly Subject Breakdown
Displays the study hours and goal status for every subject during a selected week.

- Accepts a week number from 1 to 16.
- Displays each subject's actual hours and weekly goal.
- Indicates whether the weekly goal was achieved.
- Displays the total study hours recorded for the selected week.

### 3.17 Save and Exit
Saves the current tracker information and terminates the program.

- Attempts to save the current data.
- Exits the application after the save operation.

## 4. How to Run HOURGLASS on Windows

1. Extract the complete project ZIP file into a folder.
2. Make sure GCC is installed and available in the Windows `PATH` (for example, through MinGW-w64).
3. Open the extracted project folder.
4. Double-click `RUN_HOURGLASS.bat`.
5. Wait for the message indicating that compilation was successful. The batch file then launches the newly compiled `HOURGLASS.exe`.

**Important:** Always use `RUN_HOURGLASS.bat` after changing the source code. Do not launch an old `hourglass.exe` from another folder or an old desktop shortcut. The batch file compiles the `hourglass.c` file in its own folder before running the program.

If the batch file reports that GCC cannot be found, install a C compiler such as MinGW-w64, add its `bin` folder to the Windows `PATH`, and try again. If compilation fails, read the compiler messages shown in the command window.

## 5. How the Program Works

### Step 1: Start the Program
When the program starts, it checks for the saved data file named `hourglass.dat`.

- If the main save file contains valid data, the program loads the saved tracker.
- If the main save cannot be read but a valid `hourglass.bak` file exists, the program loads the backup.
- If no valid saved data is available, the program initializes a new tracker.
- If existing save files are invalid, the program leaves them untouched and initializes a new tracker rather than overwriting them immediately.

### Step 2: Initial Setup
For a new tracker, the user is asked to:

1. Enter the number of subjects.
2. Enter the name of each subject.
3. Set the weekly study-hour goal for each subject.

The program supports a minimum of one and a maximum of eight subjects.

### Step 3: Main Menu
After initialization or loading saved data, the program displays the main menu. The user selects a feature by entering its corresponding number.

### Step 4: Perform an Operation
The program runs the function associated with the selected menu option. For example:

- Selecting `1` opens Add Study Record.
- Selecting `4` analyzes subjects' unmet weekly goals.
- Selecting `12` opens Subject Management.
- Selecting `14` displays the Semester Summary.
- Selecting `16` displays the Weekly Subject Breakdown.

After completing an operation, the program returns to the main menu.

### Step 5: Save Data or Exit
The user can select `9` to save the current data and continue using the program. Selecting `0` saves the current data and exits HOURGLASS.

## 6. Main Menu Options and Their Functions

The HOURGLASS main menu contains sixteen functional options and one exit option. Each option provides a specific function for recording, managing, or analyzing study activity.

### Option 1: Add Study Record

**Purpose:** Records the number of hours the user spends studying a particular subject on a selected semester day.

**How it works:**
1. The user enters the semester day (1–112).
2. The program displays the registered subjects.
3. The user selects a subject.
4. The user enters the number of hours studied.
5. The program checks that the daily combined total will not exceed 24 hours.
6. The entered hours are added to the selected subject's record for that day.

**Example:** If the user records 2 hours of Mathematics on Day 1 and later adds another 1 hour for Mathematics on Day 1, the record becomes 3 hours.

**Expected result:** The study hours are stored and included in the relevant summaries and productivity calculations.

### Option 2: View Study Records

**Purpose:** Displays all study records entered by the user.

**How it works:**
1. The program checks all 112 semester days.
2. It checks every registered subject for each day.
3. It displays each day and subject with a positive recorded study-hour value.

**Example:**
- Day 1 – Mathematics: 2.00 hours
- Day 2 – Computer Science: 3.00 hours
- Day 3 – English: 1.00 hour

**Expected result:** The user can review all recorded study sessions in the tracker.

### Option 3: Weekly Productivity Trend

**Purpose:** Displays the total number of study hours recorded for each week.

**How it works:**
1. The program divides the semester into 16 weeks.
2. Each week contains seven semester days.
3. The program adds the study hours from all subjects for each week.
4. It displays the weekly totals.

**Example:**
- Week 1 – 15.00 hours
- Week 2 – 18.00 hours
- Week 3 – 12.00 hours

**Expected result:** The user can identify weeks with higher or lower recorded study activity.

### Option 4: Most Neglected Subject

**Purpose:** Identifies the subject with the greatest accumulated shortfall from its weekly study goal across the completed weeks selected by the user.

**How it works:**
1. The user enters the number of completed weeks (0–16).
2. The program calculates each subject's actual study hours for every completed week.
3. It compares the actual hours with that subject's weekly goal for each week.
4. It adds the shortfalls for weeks in which the actual hours are below the goal.
5. It displays the subject with the greatest cumulative unmet goal.

**Example:** If Mathematics has a weekly goal of 5 hours and the user records 3 hours in each of two completed weeks, Mathematics has a cumulative unmet goal of 4 hours.

**Expected result:** The user can identify which subject has fallen furthest behind its weekly study target.

**Note:** Enter only weeks that have already been completed. Future weeks are not included in this analysis.

### Option 5: Study Streaks

**Purpose:** Measures consistency by counting consecutive semester days with recorded study sessions.

**How it works:**
1. The program checks the 112 semester days.
2. It identifies consecutive days with at least one study record.
3. It calculates the longest recorded streak.
4. It calculates the latest recorded streak ending on the last semester day that contains a study record.

**Example:** If the user has study records on Days 1, 2, 3, and 5, the longest streak is 3 consecutive days. The latest recorded streak is 1 day because Day 5 is the last recorded day and Day 4 has no study record.

**Expected result:** The user can review their longest and latest recorded study streaks.

**Note:** These streaks are based on semester day entries, not the actual current date.

### Option 6: Set Weekly Study Goals

**Purpose:** Establishes or updates the weekly study-hour target for each registered subject.

**How it works:**
1. The program displays each registered subject and its current weekly goal.
2. The user enters a new weekly goal for each subject.
3. The program updates the stored goals.

**Example:**
- Mathematics – 5 hours per week
- English – 3 hours per week
- Computer Science – 6 hours per week

**Expected result:** The updated goals are used in weekly goal comparisons and subject analyses.

**Note:** Each subject has one weekly goal that is applied across all 16 weeks.

### Option 7: Goal vs. Actual Hours

**Purpose:** Compares actual study hours with weekly goals for a selected week.

**How it works:**
1. The user selects a week (1–16).
2. The program calculates the actual study hours for each subject during that week.
3. It compares each actual total with the subject's weekly goal.
4. It displays the goal, actual hours, and status.

**Example:**

| Subject | Weekly Goal | Actual Hours | Status |
|---|---:|---:|---|
| Mathematics | 5 hours | 6 hours | ACHIEVED |
| English | 3 hours | 2 hours | NOT YET |
| Computer Science | 6 hours | 6 hours | ACHIEVED |

**Expected result:** The user can determine which subject goals were achieved during the selected week.

### Option 8: Productivity Graph

**Purpose:** Provides a visual representation of weekly study hours through an ASCII bar graph.

**How it works:**
1. The program calculates the total study hours for each week.
2. It compares the weekly totals to the highest weekly total.
3. It displays proportional bars using `#` symbols.
4. It prints the total hours beside each bar.

**Example:**

```text
WEEKLY PRODUCTIVITY GRAPH

W01 | ########## 10.00 hrs
W02 | #################### 20.00 hrs
W03 | ####### 7.00 hrs
W04 | ############### 15.00 hrs
```

**Expected result:** The user can compare weekly productivity through a simple text-based graph.

### Option 9: Save Data

**Purpose:** Saves the current tracker information so it can be loaded the next time the program runs.

**How it works:**
1. The program writes the current tracker data to a temporary file.
2. It finalizes the save as `hourglass.dat`.
3. It maintains a previous known-good save as `hourglass.bak` when possible.

**Expected result:** The user's registered subjects, weekly goals, and study records are preserved.

### Option 10: Edit Study Record

**Purpose:** Corrects the number of hours stored for an existing day-and-subject record.

**How it works:**
1. The user enters the semester day (1–112).
2. The user selects a registered subject.
3. The program displays the existing record, if one is available.
4. The user enters the corrected number of hours.
5. The program checks that the combined daily total will not exceed 24 hours.

**Example:** If the record for Mathematics on Day 1 is 2 hours and the correct value is 1.5 hours, the user enters `1.5` as the replacement value.

**Expected result:** The selected record is updated. Entering `0` clears the selected record.

### Option 11: Delete Study Record

**Purpose:** Removes a selected study record from the tracker.

**How it works:**
1. The user enters the semester day (1–112).
2. The user selects a registered subject.
3. The program checks whether a record exists.
4. The program sets the selected record to zero.

**Expected result:** The selected day-and-subject entry is deleted without changing other study records.

### Option 12: Manage Subjects

**Purpose:** Adds, renames, or removes subjects from the tracker.

**How it works:**
1. The user selects Add, Rename, Remove, or Back.
2. For Add, the user enters a new subject name and weekly goal.
3. For Rename, the user selects a subject and enters its new name.
4. For Remove, the user selects a subject and confirms the removal.

**Expected result:** The subject list is updated. Renaming preserves the subject's study records and goal. Removing a subject also removes its study records and goal.

**Important:** Removing a subject is permanent for the current tracker data once saved. At least one subject must remain, and the maximum number of registered subjects is eight.

### Option 13: Daily Summary

**Purpose:** Displays the study activity recorded for one selected semester day.

**How it works:**
1. The user enters a semester day (1–112).
2. The program displays every registered subject and its recorded hours for that day.
3. It calculates the combined study hours for the selected day.

**Expected result:** The user can review the distribution of study time across subjects for a specific day.

### Option 14: Semester Summary

**Purpose:** Provides an overview of recorded study activity across the 16-week semester.

**How it works:**
1. The program calculates the total hours recorded for each subject.
2. It adds all subject totals to calculate total semester study hours.
3. It counts the number of days containing at least one study record.
4. It calculates the average hours per semester day, per active day, and per week.

**Expected result:** The user receives an overall summary of study activity and time distribution throughout the semester.

### Option 15: Subject Productivity Ranking

**Purpose:** Ranks subjects according to their total recorded study hours and displays progress toward their full-semester study goals.

**How it works:**
1. The program calculates the total recorded hours for each subject.
2. It sorts subjects from the highest recorded total to the lowest.
3. It calculates each subject's semester target by multiplying its weekly goal by 16.
4. It calculates the percentage of the target represented by the recorded hours.

**Expected result:** The user can compare the amount of time recorded for each subject and review progress toward semester targets.

**Note:** The ranking reflects recorded study time only. It is not a ranking of grades or subject proficiency.

### Option 16: Weekly Subject Breakdown

**Purpose:** Displays a subject-by-subject report for one selected week.

**How it works:**
1. The user selects a week (1–16).
2. The program calculates the actual hours recorded for each subject during that week.
3. It compares each subject's actual hours with its weekly goal.
4. It displays the status for each subject and the total study hours for the week.

**Expected result:** The user can see how study time was distributed across subjects during the selected week and which weekly goals were achieved.

### Option 0: Save and Exit

**Purpose:** Saves the current tracker information and closes the program.

**How it works:**
1. The user selects `0` from the main menu.
2. The program attempts to save the current tracker data.
3. The application exits.

**Expected result:** The program closes after attempting to preserve the latest tracker information.

## 6. Important Program Information

- **Programming Language:** C (C11 standard)
- **Program Type:** Console-based application
- **Tracking Period:** 16 weeks
- **Total Tracking Days:** 112 days
- **Days per Week:** 7
- **Minimum Subjects:** 1
- **Maximum Subjects:** 8
- **Maximum Combined Recorded Study Hours per Day:** 24 hours
- **Data Storage:** Local binary files (`hourglass.dat` and `hourglass.bak`)

## 7. Programming Concepts Used

HOURGLASS demonstrates several fundamental programming concepts in C.

| Programming Concept | Application in the Program |
|---|---|
| Variables and Data Types | Store study hours, days, goals, and menu selections. |
| Selection Statements | Handle menu choices and validate user input using `if`, `else`, and `switch`. |
| Repetition Statements | Use loops to process subjects, days, weeks, and menu operations. |
| Arrays | Store subject names, weekly goals, and daily study records. |
| Strings | Store and process subject names. |
| Pointers | Pass tracker data to functions and modify it. |
| Structures | Organize related study information using the `Tracker` structure. |
| User-Defined Functions | Divide the program into smaller and reusable operations. |
| File Handling | Save and load tracker information using binary file operations. |
| Input Validation | Check menu selections, day and week ranges, subject selections, and study-hour values. |

## 8. Data Organization

The program uses a structure named `Tracker` to organize the user's information.

It contains:

- `subjectCount` – Stores the number of registered subjects.
- `subjects` – Stores the names of the registered subjects.
- `weeklyGoal` – Stores the weekly study-hour goal for each subject.
- `hours` – Stores the daily study hours for every subject throughout the 112-day semester.

The daily study records are organized using a two-dimensional array. The first dimension represents the semester day, while the second dimension represents the subject.

## 9. Compilation and Execution

### Requirements

- A C compiler that supports the C11 standard, such as GCC.
- Visual Studio Code or another code editor (optional).
- A terminal or command prompt.

### Compile the Program

Open the terminal in the folder containing `hourglass.c` and execute:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic hourglass.c -o hourglass.exe
```

### Run the Program

In Windows PowerShell, execute:

```powershell
.\hourglass.exe
```

On Linux or macOS, compile without the `.exe` extension and run:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic hourglass.c -o hourglass
./hourglass
```

If compilation is successful, HOURGLASS will start in the terminal.

## 10. File Structure

The project can be organized as follows:

```text
HOURGLASS/
│
├── hourglass.c
├── README.md
├── INSTRUCTIONS and GUIDES.md
├── TESTING.md
├── hourglass.dat       (generated automatically)
├── hourglass.bak       (generated automatically when a backup is created)
└── hourglass.tmp       (temporary file used during saving)
```

**Note:** The data files are created by the program when needed. They do not need to be created manually. Keep the save files in the same working directory as the program when moving or backing up your tracker data.

## 11. Data Saving and Recovery

HOURGLASS stores data locally in binary format.

- `hourglass.dat` contains the current saved tracker data.
- `hourglass.bak` stores a previous known-good save when available.
- `hourglass.tmp` is used temporarily while a save is being written.

When the program starts, it first attempts to load `hourglass.dat`. If that file is invalid or cannot be read, the program attempts to load `hourglass.bak`. If the backup is successfully loaded, the program preserves it while preparing the next save.

The program can also read the earlier unversioned tracker file format. After the data is saved using the updated program, it is written in the newer versioned format.

**Recommendation:** Keep a separate copy of your `hourglass.dat` and `hourglass.bak` files if you want an additional backup of your study records.

## 12. Limitations

- The program supports a maximum of eight registered subjects.
- The tracking period is limited to 112 days or 16 weeks.
- Each day can contain no more than 24 combined recorded study hours.
- Weekly study goals are assigned per subject and remain the same across all weeks unless updated.
- Study streaks are based on recorded semester days rather than actual calendar dates.
- The program uses a console interface and does not have a graphical user interface.
- Data is stored locally in binary files on the computer running the program.
- Subject productivity rankings are based on recorded study hours and goal progress, not grades or academic mastery.

## 13. Conclusion

HOURGLASS provides students with an organized way to monitor their study habits and productivity. Through daily study records, editable entries, subject management, weekly goals, productivity trends, study streaks, summaries, rankings, and text-based graphs, users can better understand their study patterns and identify areas that may need more attention.

By making study time measurable and organized, HOURGLASS encourages students to become more consistent, responsible, and mindful of their academic activities.

**HOURGLASS — Make Every Hour Count.**
