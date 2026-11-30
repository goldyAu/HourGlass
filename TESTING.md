# HOURGLASS Test Notes

The updated source was compiled with:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow hourglass.c -o hourglass
```

The compiler completed without warnings in this environment.

The following behaviors were exercised in scripted runs:

- Initial setup and subject registration.
- Adding study records.
- Editing and deleting records.
- Adding and renaming subjects.
- Daily and semester summaries.
- Subject ranking and weekly subject breakdown.
- Goal-gap analysis using a selected number of completed weeks.
- Saving and reloading tracker data.
- Recovering from a deliberately damaged main save using the backup.
- Repeated recovery to verify that the known-good backup is preserved.

An AddressSanitizer and UndefinedBehaviorSanitizer run also completed without reported issues for the scripted feature test.

These tests do not replace testing on the user's target computer and compiler.
