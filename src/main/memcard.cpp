#include "common.h"
#include "main/memcard.h"

#ifdef SKIP_ASM
bool cMCOverlayManager::mSaveInProgress = false;
#endif

INCLUDE_ASM("main/memcard", _$_17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::~cMCOverlayManager()
{
    mSaveInProgress = false;
}
#endif

INCLUDE_ASM("main/memcard", func_001CE5B0);

INCLUDE_ASM("main/memcard", readFile__17cMCOverlayManageriPci);
#ifdef SKIP_ASM
void cMCOverlayManager::readFile(int file, char* data, int size)
{
    mpMemCard->StartFileSlotRead(file, data, size);
    mLoadedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", readClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::readClose()
{
    mpMemCard->SetReadClose();
}
#endif

INCLUDE_ASM("main/memcard", readSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::readSetSize(int size)
{
    mpMemCard->SetDataSize(size);
    mSize = size;
}
#endif

INCLUDE_ASM("main/memcard", func_001CE778);

INCLUDE_ASM("main/memcard", writeClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::writeClose()
{
    mpMemCard->SetWriteClose();
}
#endif

INCLUDE_ASM("main/memcard", writeSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::writeSetSize(int size)
{
    mpMemCard->SetDataSize(size);
    mSize = size;
}
#endif

INCLUDE_ASM("main/memcard", func_001CE8F8);

INCLUDE_ASM("main/memcard", func_001CE9F8);

INCLUDE_ASM("main/memcard", func_001CEE28);

INCLUDE_ASM("main/memcard", func_001CEE68);

INCLUDE_ASM("main/memcard", func_001CEEB0);

INCLUDE_ASM("main/memcard", func_001CEEE0);

INCLUDE_ASM("main/memcard", func_001CEF78);

INCLUDE_ASM("main/memcard", func_001CF040);

INCLUDE_ASM("main/memcard", func_001CF628);

INCLUDE_ASM("main/memcard", func_001CF648);

INCLUDE_ASM("main/memcard", func_001CF698);

INCLUDE_ASM("main/memcard", func_001CF6E8);

INCLUDE_ASM("main/memcard", func_001CF8D0);

INCLUDE_ASM("main/memcard", func_001CF918);

INCLUDE_ASM("main/memcard", func_001CFAA8);

INCLUDE_ASM("main/memcard", func_001CFBC8);

INCLUDE_ASM("main/memcard", func_001CFCF8);

INCLUDE_ASM("main/memcard", func_001CFEE0);

INCLUDE_ASM("main/memcard", func_001D0150);

INCLUDE_ASM("main/memcard", func_001D0240);

INCLUDE_ASM("main/memcard", func_001D02E8);

INCLUDE_ASM("main/memcard", func_001D0358);

INCLUDE_ASM("main/memcard", func_001D0420);

INCLUDE_ASM("main/memcard", func_001D04D8);

INCLUDE_ASM("main/memcard", func_001D05F8);

INCLUDE_ASM("main/memcard", func_001D06A8);

INCLUDE_ASM("main/memcard", func_001D0740);

INCLUDE_ASM("main/memcard", func_001D07D8);

INCLUDE_ASM("main/memcard", func_001D0870);

INCLUDE_ASM("main/memcard", func_001D08B8);

INCLUDE_ASM("main/memcard", func_001D0A38);

INCLUDE_ASM("main/memcard", func_001D0EC8__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", func_001D0F20);

INCLUDE_ASM("main/memcard", func_001D0FF0);

INCLUDE_ASM("main/memcard", func_001D10B8);

INCLUDE_ASM("main/memcard", func_001D11B0);

INCLUDE_ASM("main/memcard", func_001D1268);

INCLUDE_ASM("main/memcard", func_001D12F0);

INCLUDE_ASM("main/memcard", func_001D1498);

INCLUDE_ASM("main/memcard", func_001D1720);

INCLUDE_ASM("main/memcard", func_001D17C8);

INCLUDE_ASM("main/memcard", func_001D1978);

INCLUDE_ASM("main/memcard", func_001D1A10);

INCLUDE_ASM("main/memcard", func_001D1AC0);

INCLUDE_ASM("main/memcard", func_001D1BC0);

INCLUDE_ASM("main/memcard", func_001D1C30);

INCLUDE_ASM("main/memcard", WriteFile__17cMCOverlayManagerPCcPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFile(const char* name, char* data, int size)
{
    mSaveInProgress = true;
    mpMemCard->StartFileSlotWrite(name, data, size);
    mSavedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", WriteFile__17cMCOverlayManagerPCUsPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFile(const unsigned short* name, char* data, int size)
{
    mSaveInProgress = true;
    mpMemCard->StartFileSlotWrite(name, data, size);
    mSavedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", WriteFile__17cMCOverlayManageriPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFile(int slot, char* data, int size)
{
    mSaveInProgress = true;
    mpMemCard->StartFileSlotWrite(slot, data, size);
    mSavedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", cleanUp__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::cleanUp()
{
    mpMemCard->CleanUp();
}
#endif

INCLUDE_ASM("main/memcard", GetMaxFiles__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::GetMaxFiles()
{
    return mMaxFiles < mpMemCard->GetMaxFiles() ? mMaxFiles : mpMemCard->GetMaxFiles();
}
#endif

INCLUDE_ASM("main/memcard", WriteData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteData(char* data, int size)
{
    mSaveInProgress = true;
    mSavedSize += size;
    mpMemCard->WriteData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", func_001D1F60);

INCLUDE_ASM("main/memcard", ReadData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::ReadData(char* data, int size)
{
    mLoadedSize += size;
    mpMemCard->ReadData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2010);

INCLUDE_ASM("main/memcard", func_001D2078);

INCLUDE_ASM("main/memcard", func_001D2140);

INCLUDE_ASM("main/memcard", isManagerDone__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerDone()
{
    return mState == 1;
}
#endif

INCLUDE_ASM("main/memcard", isManagerLoaded__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerLoaded()
{
    return mState == 0x21;
}
#endif

INCLUDE_ASM("main/memcard", isManagerSaved__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerSaved()
{
    return mSaved;
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightNextDevice__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightNextDevice()
{
    if (Unknown21C < Unknown218 - 1) {
        Unknown21C++;
    } else if (mWrapItems) {
        Unknown21C = 0;
    }
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightPrevDevice__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightPrevDevice()
{
    if (Unknown21C > 0) {
        Unknown21C--;
    } else if (mWrapItems) {
        Unknown21C = Unknown218 - 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightPrevFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightPrevFile()
{
    if (mFileCursor > 0) {
        mFileCursor--;
    } else if (mWrapItems) {
        mFileCursor = GetMaxFiles() - 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightNextFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightNextFile()
{
    if (mFileCursor < GetMaxFiles() - 1) {
        mFileCursor++;
    } else if (mWrapItems) {
        mFileCursor = 0;
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D22C8);

INCLUDE_ASM("main/memcard", func_001D2320);

INCLUDE_ASM("main/memcard", func_001D23B0);

INCLUDE_ASM("main/memcard", func_001D2428);

INCLUDE_ASM("main/memcard", func_001D24A0);

INCLUDE_ASM("main/memcard", func_001D24F8);

INCLUDE_ASM("main/memcard", func_001D2588);

INCLUDE_ASM("main/memcard", func_001D2600);

INCLUDE_ASM("main/memcard", func_001D2648);

INCLUDE_ASM("main/memcard", func_001D2690);

INCLUDE_ASM("main/memcard", func_001D26D8);

INCLUDE_ASM("main/memcard", func_001D2770);

INCLUDE_ASM("main/memcard", func_001D2808);

INCLUDE_ASM("main/memcard", func_001D28A0);

INCLUDE_ASM("main/memcard", func_001D2938);

INCLUDE_ASM("main/memcard", func_001D29D0);

INCLUDE_ASM("main/memcard", func_001D2A28);

INCLUDE_ASM("main/memcard", func_001D2AA0);

INCLUDE_ASM("main/memcard", func_001D2B38);

INCLUDE_ASM("main/memcard", func_001D2B90);

INCLUDE_ASM("main/memcard", func_001D2BE8);

INCLUDE_ASM("main/memcard", func_001D2C78);

INCLUDE_ASM("main/memcard", func_001D2CF0);

INCLUDE_ASM("main/memcard", func_001D2D50);

void func_001D2F50()
{
}

void func_001D2F58()
{
}

INCLUDE_ASM("main/memcard", func_001D2F60);

void func_001D2F98()
{
}

INCLUDE_ASM("main/memcard", func_001D2FA0);

void func_001D2FC0()
{
}

INCLUDE_ASM("main/memcard", func_001D2FC8);

INCLUDE_ASM("main/memcard", func_001D2FE8);

INCLUDE_ASM("main/memcard", func_001D3818);

INCLUDE_ASM("main/memcard", isSaveInProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isSaveInProgress()
{
    return static_cast<int>(mSaveInProgress) != 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001D39A0);

void func_001D3A48()
{
}

void func_001D3A50()
{
}

void func_001D3A58()
{
}

void func_001D3A60()
{
}

void func_001D3A68()
{
}

void func_001D3A70()
{
}

void func_001D3A78()
{
}

void func_001D3A80()
{
}

void func_001D3A88()
{
}

void func_001D3A90()
{
}

void func_001D3A98()
{
}

void func_001D3AA0()
{
}

void func_001D3AA8()
{
}

void func_001D3AB0()
{
}

void func_001D3AB8()
{
}

INCLUDE_ASM("main/memcard", func_001D3AC0);

INCLUDE_ASM("main/memcard", func_001D3AC8);

void func_001D3AD0()
{
}

void func_001D3AD8()
{
}

void func_001D3AE0()
{
}

void func_001D3AE8()
{
}

INCLUDE_ASM("main/memcard", func_001D3AF0);

void func_001D3AF8()
{
}

INCLUDE_ASM("main/memcard", func_001D3B00);
