# HOURGLASS

HOURGLASS is a C-based Study Habit and Productivity Tracker that helps students monitor daily study hours, set weekly goals, track study streaks, identify subjects falling behind their goals, and evaluate academic productivity through weekly trends and graphs.

## Features

- Register up to 8 subjects and set weekly study-hour goals.
- Add, view, edit, and delete daily study records across a 16-week (112-day) semester.
- Review weekly productivity trends and weekly subject breakdowns.
- Compare weekly goals with actual study hours.
- Identify the subject with the greatest unmet goal across completed weeks.
- Track longest and latest recorded study streaks.
- View daily and semester summaries.
- Rank subjects by total recorded study hours and full-semester goal progress.
- Add, rename, and remove subjects while preserving or intentionally removing their associated records.
- Save and reload tracker data, with a versioned save format and backup recovery.

## Requirements

- A C compiler that supports C11 (for example, GCC).

## Run on Windows

1. Make sure GCC is installed and available in your Windows `PATH` (for example, through MinGW-w64).
2. Double-click `RUN_HOURGLASS.bat`.
3. The batch file compiles the current `hourglass.c` source into `HOURGLASS.exe` and launches that newly built executable.

Using the batch file helps prevent accidentally running an older executable.

To compile manually in PowerShell:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow hourglass.c -o HOURGLASS.exe
.\HOURGLASS.exe
```

Run on Linux/macOS:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow hourglass.c -o hourglass
./hourglass
```

Run on Linux/macOS:

```bash
./hourglass
```

## Data files

The application creates these files in its working directory:

- `hourglass.dat` — current tracker data.
- `hourglass.bak` — previous known-good save used for recovery.
- `hourglass.tmp` — temporary file used while saving; normally removed after a successful save.

The application can read the previous unversioned `Tracker` save format and writes the newer versioned format on the next save. Keep the data files together with the executable when moving the project to another folder.

## Tracking model

The semester is represented as 16 weeks, with 7 days per week (112 tracking days). The application records study hours by day and subject. Each day's combined recorded study time is limited to 24 hours. Weekly goals are compared against each subject's recorded hours for the selected week.
