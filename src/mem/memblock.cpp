#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "string.h"
#endif

INCLUDE_ASM("mem/memblock", MEM_initblock);
#ifdef SKIP_ASM
// Writes a block's header, and after its data the end mark and the name. Returns the length of it all.
int MEM_initblock(MEMBLOCK* block, const char* name, int size, int infosize, int type, MEMBLOCK* prev, MEMBLOCK* next)
{
    char* end;

    block->signature = MEMSIG_BLOCK;
    block->next = next;
    block->prev = prev;
    block->type = type;
    block->size = size;
    end = reinterpret_cast<char*>(block) + (size + sizeof(MEMBLOCK));
    if (type & MEMF_ENDMARK) {
        unsigned int mark = 0x42454E44; // "BEND"
        int i = 4;
        char* dest = end;
        for (; i != 0; i--) {
            *dest++ = mark >> 24;
            mark <<= 8;
        }
    }
    if (type & MEMF_ENDVALUE) {
        unsigned int value = 0;
        char* dest = end + 12;
        for (int i = 4; i != 0; i--) {
            *dest++ = value;
            value >>= 8;
        }
    }
    end += infosize;
    if (name && (type & MEMF_NAME)) {
        libc__strcpy_newlib_(end, name);
        end += func_002FD260(end) + 1;
    }
    return end - reinterpret_cast<char*>(block);
}
#endif
