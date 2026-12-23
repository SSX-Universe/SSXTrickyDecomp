#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_0016DF80.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016DF80__FPCci);
#ifdef SKIP_ASM
int func_0016DF80(const char* name, int length)
{
    int left = length ? length : -1;
    int hash = 0;
    int letter = *name;
    while (letter && left) {
        hash = (hash << 23) ^ (hash >> 7) ^ letter;
        letter = *++name;
        left--;
    }
    return hash;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016DFD0__FPPvi);
#ifdef SKIP_ASM
void* func_0016DFD0(void** file, int offset)
{
    return static_cast<char*>(*file) + offset;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016DFE0__FPPviPCci);
#ifdef SKIP_ASM
int func_0016DFE0(void** file, int offset, const char* name, int hash)
{
    tCamFileNode* node = static_cast<tCamFileNode*>(func_0016DFD0(file, offset));
    if (node->Left != -1) {
        int found = func_0016DFE0(file, node->Left, name, hash);
        if (found != -1) {
            return found;
        }
    }
    if (node->Right != -1) {
        int found = func_0016DFE0(file, node->Right, name, hash);
        if (found != -1) {
            return found;
        }
    }
    if (node->OtherHash == hash) {
        return offset;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016E098__FPPviPCci);
#ifdef SKIP_ASM
int func_0016E098(void** file, int offset, const char* name, int hash)
{
    tCamFileNode* node = static_cast<tCamFileNode*>(func_0016DFD0(file, offset));
    if (node->Left != -1) {
        int found = func_0016E098(file, node->Left, name, hash);
        if (found != -1) {
            return found;
        }
    }
    if (node->Right != -1) {
        int found = func_0016E098(file, node->Right, name, hash);
        if (found != -1) {
            return found;
        }
    }
    if (node->Hash == hash && libc__strcmp(node->Name, name) == 0) {
        return offset;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016E168__FPPvPCc);
#ifdef SKIP_ASM
int func_0016E168(void** file, const char* name)
{
    int root = static_cast<tCamFileHeader*>(*file)->Root;
    if (root != -1) {
        return func_0016DFE0(file, root, name, func_0016DF80(name, 0));
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016E1D8__FPPvPCc);
#ifdef SKIP_ASM
int func_0016E1D8(void** file, const char* name)
{
    int root = static_cast<tCamFileHeader*>(*file)->Root;
    if (root != -1) {
        return func_0016E098(file, root, name, func_0016DF80(name, 0));
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016E248__FPPvPCci);
#ifdef SKIP_ASM
void* func_0016E248(void** file, const char* name, int kind)
{
    if (*file == 0) {
        return 0;
    }
    int offset = static_cast<tCamFileHeader*>(*file)->First[kind];
    if (offset != -1) {
        int hash = func_0016DF80(name, 0);
        do {
            tCamFileRecord* record = static_cast<tCamFileRecord*>(func_0016DFD0(file, offset));
            if (record->Hash == hash && libc__strcmp(record->Name, name) == 0) {
                return func_0016DFD0(file, record->Data);
            }
            offset = record->Next;
        } while (offset != -1);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016E318__FPPvPCcT1i);
#ifdef SKIP_ASM
void* func_0016E318(void** file, const char* name, const char* suffix, int kind)
{
    if (*file == 0) {
        return 0;
    }
    int offset = func_0016E1D8(file, suffix);
    if (offset != -1) {
        offset = static_cast<tCamFileNode*>(func_0016DFD0(file, offset))->First;
        if (offset != -1) {
            int hash = func_0016DF80(name, 0);
            do {
                tCamFileRecord* record = static_cast<tCamFileRecord*>(func_0016DFD0(file, offset));
                if (record->Hash == hash && libc__strcmp(record->Name, name) == 0) {
                    return func_0016DFD0(file, record->Data);
                }
                offset = record->NextWithSuffix;
            } while (offset != -1);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016E408__FPPvi);
#ifdef SKIP_ASM
void* func_0016E408(void** file, int kind)
{
    if (*file == 0) {
        return 0;
    }
    int offset = static_cast<tCamFileHeader*>(*file)->First[kind];
    if (offset != -1) {
        tCamFileRecord* record = static_cast<tCamFileRecord*>(func_0016DFD0(file, offset));
        return func_0016DFD0(file, record->Data);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DF80", func_0016E468__FPPvPvi);
#ifdef SKIP_ASM
void* func_0016E468(void** file, void* data, int kind)
{
    if (*file == 0) {
        return 0;
    }
    int offset = static_cast<tCamFileRecord*>(data)[-1].Next;
    if (offset != -1) {
        tCamFileRecord* record = static_cast<tCamFileRecord*>(func_0016DFD0(file, offset));
        return func_0016DFD0(file, record->Data);
    }
    return 0;
}
#endif
