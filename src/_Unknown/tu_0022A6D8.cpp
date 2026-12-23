#include "common.h"
#include "realmem.h"
#include "ai/aiworld.h"

extern cAIUnknownRefMan D_00346488;
#include "sound/icepick/worldsound.h"

INCLUDE_ASM("_Unknown/tu_0022A6D8", CreateAudioGrid__11cWorldSound);
#ifdef SKIP_ASM
// Lays the grid over the course's cells, then links every audio instance into the cells it touches: first in a
// temporary block with room for four links per instance, then in one of the size that was used.
int cWorldSound::CreateAudioGrid()
{
    Width = D_00346488.Resolver.Table ? D_00346488.Resolver.Table->Unknown2C : 0;
    Height = D_00346488.Resolver.Table ? D_00346488.Resolver.Table->Unknown30 : 0;
    Cells = new ("AudioTGroups", 0) tAudioGridCell[Width * Height];
    Origin = t2Vector(D_00346488.Resolver.Table->Unknown04, D_00346488.Resolver.Table->Unknown08);
    CellSize = D_00346488.Resolver.Table->Unknown28;
    int i;
    int j;
    // As in retail, a cell's X comes from its row and its Y from its column.
    for (i = 0; i < Width; i++) {
        for (j = 0; j < Height; j++) {
            int cell = j * Width + i;
            Cells[cell].Min = t2Vector(Origin.Vector.X + CellSize * j, Origin.Vector.Y + CellSize * i);
            Cells[cell].Max =
                t2Vector(Origin.Vector.X + CellSize * (j + 1), Origin.Vector.Y + CellSize * (i + 1));
            Cells[cell].Head = 0;
        }
    }
    if (NumInstances) {
        MaxNodes = NumInstances * 4;
        tAudioGridNode* temp = new ("TEMP GRID NODES", 0x10) tAudioGridNode[MaxNodes];
        Nodes = temp;
        NumNodes = 0;
        for (i = 0; i < NumInstances; i++) {
            AddInstanceToGrid(&Instances[i]);
        }
        Nodes = new ("GRID NODES", 0) tAudioGridNode[NumNodes];
        MEM_copy(Nodes, temp, NumNodes * sizeof(tAudioGridNode));
        for (i = 0; i < NumNodes; i++) {
            if (Nodes[i].Next) {
                Nodes[i].Next = Nodes + (Nodes[i].Next - temp);
            }
        }
        for (i = 0; i < Width; i++) {
            for (j = 0; j < Height; j++) {
                int cell = j * Width + i;
                if (Cells[cell].Head) {
                    Cells[cell].Head = Nodes + (Cells[cell].Head - temp);
                }
            }
        }
        delete temp;
    }
    return 1;
}
#endif
