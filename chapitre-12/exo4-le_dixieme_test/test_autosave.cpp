#include "NkRefAutosave.h"

#include <cstring>
#include <iostream>

using nkref::NkRefAutosave;
using nkref::NkString;

static bool test(int number, const char* description, bool passed) {
    std::cout << number << ". " << description << ' '
              << (passed ? "OK" : "ECHEC") << '\n';
    return passed;
}

static bool equals(const NkString& value, const char* expected) {
    return std::strcmp(value.CStr(), expected) == 0;
}

int main() {
    bool allPassed = true;

    NkRefAutosave noChanges(60.0f);
    bool savedWithoutChanges = false;
    for (int i = 0; i < 3600; ++i) {
        savedWithoutChanges = noChanges.Tick(1.0f) || savedWithoutChanges;
    }
    allPassed &= test(1, "no save without changes for one hour",
                      !savedWithoutChanges);

    NkRefAutosave interval(60.0f);
    interval.Touch();
    bool savedTooEarly = false;
    for (int i = 0; i < 59; ++i) {
        savedTooEarly = interval.Tick(1.0f) || savedTooEarly;
    }
    allPassed &= test(2, "change is not saved before interval",
                      !savedTooEarly);
    allPassed &= test(3, "change is saved at interval",
                      interval.Tick(1.0f));

    interval.Saved();
    bool savedAgainWithoutChanges = false;
    for (int i = 0; i < 3600; ++i) {
        savedAgainWithoutChanges =
            interval.Tick(1.0f) || savedAgainWithoutChanges;
    }
    allPassed &= test(4, "no save after Saved without new changes",
                      !savedAgainWithoutChanges);

    NkRefAutosave afterIdle(10.0f);
    afterIdle.Tick(100.0f);
    afterIdle.Touch();
    allPassed &= test(5, "change after long idle saves immediately",
                      afterIdle.Tick(0.0f));

    NkRefAutosave pending(10.0f);
    pending.Touch();
    const bool dueBeforeSaved = pending.Tick(10.0f);
    pending.Saved();
    const bool noPendingSave = !pending.Tick(0.0f);
    pending.Touch();
    const bool timerWasReset = !pending.Tick(0.0f);
    allPassed &= test(6, "Saved cancels a pending save",
                      dueBeforeSaved && noPendingSave && timerWasReset);

    const NkString documentPath("D:/planches/personnages.nkref");
    const NkString backupPath = NkRefAutosave::BackupPath(documentPath);
    allPassed &= test(7, "backup path differs from document",
                      !equals(backupPath, documentPath.CStr()));
    allPassed &= test(
        8, "backup path starts with document path",
        backupPath.Length() >= documentPath.Length() &&
            std::strncmp(backupPath.CStr(), documentPath.CStr(),
                         documentPath.Length()) == 0);

    const NkString unnamedBackup =
        NkRefAutosave::BackupPath(NkString());
    allPassed &= test(
        9, "unnamed document has a backup path",
        equals(unnamedBackup, "planche-sans-nom.nkref.auto"));

    NkRefAutosave negativeDelta(10.0f);
    negativeDelta.Touch();
    negativeDelta.Tick(-1.0f);
    allPassed &= test(10, "negative dt does not advance elapsed time",
                      negativeDelta.Tick(10.0f));

    if (allPassed) {
        std::cout << "ALL TESTS PASS\n";
        return 0;
    }

    return 1;