#pragma once

#include "NKContainers/String/NkString.h"
#include "NKCore/NkTypes.h"

namespace nkref {

using nkentseu::NkString;
using nkentseu::float32;

class NkRefAutosaveModif {
public:
    explicit NkRefAutosaveModif(float32 interval) : mInterval(interval) {}

    void Touch() {
        mChanged = true;
        mElapsed = 0.0f;
    }

    bool Tick(float32 dt) {
        if (dt > 0.0f) {
            mElapsed += dt;
        }
        return mChanged && mElapsed >= mInterval;
    }

    void Saved() {
        mChanged = false;
        mElapsed = 0.0f;
    }

    static NkString BackupPath(const NkString& documentPath) {
        if (documentPath.Empty()) {
            return NkString("planche-sans-nom.nkref.auto");
        }

        NkString backupPath(documentPath);
        backupPath += ".auto";
        return backupPath;
    }

private:
    float32 mInterval;
    float32 mElapsed = 0.0f;
    bool mChanged = false;
};

} // namespace nkref
