#include "common.h"

#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bx/appman.h"
#include "math/matrix.h"
#include "render/charmodel.h"
#include "render/ps2graphicsman.h"
#include "_Unknown/tu_00203E98.h"

#include <string.h>

int func_002FD398(const char* a, const char* b, int length); // like strncmp
inline void* operator new(unsigned int, void* where) { return where; }
void func_00250C10(float angle, float* sine, float* cosine); // the sine and cosine of an angle

// The matrix of a position and three angles (radians).
static inline void setFrameMatrix(t4Matrix& matrix, const t3Vector& position, const t3Vector& angles)
{
    float sinX;
    float cosX;
    float sinY;
    float cosY;
    float sinZ;
    float cosZ;
    func_00250C10(angles.Vector.X, &sinX, &cosX);
    func_00250C10(angles.Vector.Y, &sinY, &cosY);
    func_00250C10(angles.Vector.Z, &sinZ, &cosZ);
    float sinXsinY = sinX * sinY;
    float cosXsinY = cosX * sinY;
    float cosXsinZ = cosX * sinZ;
    float sinXcosZ = sinX * cosZ;
    matrix.Rows[0].Vector.X = cosY * cosZ;
    matrix.Rows[0].Vector.Y = -cosY * sinZ;
    matrix.Rows[0].Vector.Z = sinY;
    matrix.Rows[0].Vector.W = 0.0f;
    matrix.Rows[1].Vector.X = sinXsinY * cosZ + cosXsinZ;
    matrix.Rows[1].Vector.Y = cosX * cosZ - sinXsinY * sinZ;
    matrix.Rows[1].Vector.Z = -sinX * cosY;
    matrix.Rows[1].Vector.W = 0.0f;
    matrix.Rows[2].Vector.X = sinX * sinZ - cosXsinY * cosZ;
    matrix.Rows[2].Vector.Y = cosXsinZ * sinY + sinXcosZ;
    matrix.Rows[2].Vector.Z = cosX * cosY;
    matrix.Rows[2].Vector.W = 0.0f;
    matrix.Rows[3].Vector.X = position.Vector.X;
    matrix.Rows[3].Vector.Y = position.Vector.Y;
    matrix.Rows[3].Vector.Z = position.Vector.Z;
    matrix.Rows[3].Vector.W = 1.0f;
}

t3Vector D_003D2958(1.0f, 0.9645f, 0.0f);
t3Vector D_003D2968(1.0f, 0.4746f, 0.0f);
t3Vector D_003D2978(1.0f, 0.0758f, 0.002f);
t4Matrix D_00341FC0[50]; // the bones' matrices of the model that is drawn
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_002057A0__14cUnknown205018iP8t4Matrix);
#ifdef SKIP_ASM
// Poses the joints whose parent is the given one, from its matrix, and theirs in turn.
void cUnknown205018::func_002057A0(int parent, t4Matrix* matrix)
{
    for (int i = 0; i < Header->Unknown42; i++) {
        if (Unknown18[i].Unknown12 == parent) {
            t4Matrix& joint = Unknown04[i];
            joint = *matrix;
            t4Matrix local;
            setFrameMatrix(local, Unknown00->Unknown108[i], Unknown00->Unknown000[i]);
            joint *= local;
            func_002057A0(i, &Unknown04[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_002059F8__14cUnknown205018iP8t4Matrix);
#ifdef SKIP_ASM
// Where a point that is fixed to a joint is.
t4Vector cUnknown205018::func_002059F8(int index, t4Matrix* matrices)
{
    const tUnknown205080Unknown1C& point = Unknown1C[index];
    return matrices[point.UnknownC] * t4Vector(point.Unknown0.Vector.X, point.Unknown0.Vector.Y, point.Unknown0.Vector.Z, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00205A78__14cUnknown205018P8t4MatrixPvT2);
#ifdef SKIP_ASM
// Poses the body, then the two arms or legs (joints 16 to 18 and 13 to 15) towards what they are given.
void cUnknown205018::func_00205A78(t4Matrix* matrix, void* first, void* second)
{
    {
        t4Matrix& joint = Unknown04[0];
        joint = *matrix;
        t4Matrix local;
        setFrameMatrix(local, Unknown00->Unknown108[0], Unknown00->Unknown000[0]);
        joint *= local;
    }
    for (int i = 1; i < 13; i++) {
        t4Matrix& joint = Unknown04[i];
        joint = Unknown04[Unknown18[i].Unknown12];
        t4Matrix local;
        setFrameMatrix(local, Unknown00->Unknown108[i], Unknown00->Unknown000[i]);
        joint *= local;
    }
    func_00205E98(16, 17, 18, first, Unknown04);
    func_00205E98(13, 14, 15, second, Unknown04);
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00205E98__14cUnknown205018iiiPvP8t4Matrix);

INCLUDE_ASM("_Unknown/tu_002057A0", func_00206818__14cUnknown205018PP14cUnknown205018);
#ifdef SKIP_ASM
// Poses every joint from its parent, which may be in another part.
void cUnknown205018::func_00206818(cUnknown205018** parts)
{
    for (int i = 0; i < Header->Unknown42; i++) {
        t4Matrix& joint = Unknown04[i];
        joint = parts[Unknown18[i].Unknown10]->Unknown04[Unknown18[i].Unknown12];
        t4Matrix local;
        setFrameMatrix(local, Unknown00->Unknown108[i], Unknown00->Unknown000[i]);
        Unknown04[i] *= local;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", _$_10tCharModel);
#ifdef SKIP_ASM
tCharModel::~tCharModel()
{
    Parts = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00206AC0__10tCharModelPC20tUnknown205080HeaderPCv);
#ifdef SKIP_ASM
// Loads a part in place of the one with the same part ID, or in the first free place.
void tCharModel::func_00206AC0(const tUnknown205080Header* header, const void* data)
{
    int index = Unknown08[header->Unknown4A];
    if (index < 0) {
        index = 0;
        while (index < NumParts && Parts[index].Header) {
            index++;
        }
    }
    Unknown08[header->Unknown4A] = index;
    Parts[index].func_00205080(header, data);
    func_00206C10();
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00206B60__FPC26tMdfBlendedMatrixComponentT0);
#ifdef SKIP_ASM
int func_00206B60(const tMdfBlendedMatrixComponent* a, const tMdfBlendedMatrixComponent* b)
{
    return a->m_iMatrixId == b->m_iMatrixId && a->m_iPartId == b->m_iPartId && a->m_iWeight == b->m_iWeight;
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00206B88__FPC17tMdfBlendedMatrixT0);
#ifdef SKIP_ASM
int func_00206B88(const tMdfBlendedMatrix* a, const tMdfBlendedMatrix* b)
{
    if (a->m_iNumMatrices != b->m_iNumMatrices) {
        return 0;
    }
    for (int i = 0; i < a->m_iNumMatrices; i++) {
        if (!func_00206B60(&a->m_matrixList[i], &b->m_matrixList[i])) {
            return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00206C10__10tCharModel);
#ifdef SKIP_ASM
// Gathers the parts' blended matrices, each different one once.
void tCharModel::func_00206C10()
{
    for (int i = 0; i < NumParts; i++) {
        cUnknown205018* part = &Parts[i];
        const tUnknown205080Header* header = part->Header;
        if (!header) {
            break;
        }
        for (int j = 0; j < header->Unknown3C; j++) {
            tMdfBlendedMatrix* matrix = &part->Unknown2C[j];
            int id;
            for (id = 0; id < NumBlendedMatrices; id++) {
                if (func_00206B88(&BlendedMatrices[id], matrix)) {
                    break;
                }
            }
            if (id == NumBlendedMatrices) {
                BlendedMatrices[id].m_iNumMatrices = matrix->m_iNumMatrices;
                BlendedMatrices[id].m_matrixList = matrix->m_matrixList;
                BlendedMatrices[id].m_iMatrixId = id;
                NumBlendedMatrices++;
            }
            matrix->m_iMatrixId = id;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00206D68__10tCharModeli);
#ifdef SKIP_ASM
void tCharModel::func_00206D68(int numParts)
{
    Parts = reinterpret_cast<cUnknown205018*>(Unknown58F4->func_00203F60(numParts * sizeof(cUnknown205018)));
    for (int i = 0; i < numParts; i++) {
        cUnknown205018* part = &Parts[i];
        part->Unknown00 = 0;
        part->Unknown04 = 0;
        part->Header = 0;
        part->IsScaled = 0;
        part->Unknown40 = Unknown58F4;
        part->Unknown44 = Unknown58F8;
    }
    NumParts = numParts;
    for (int i = 0; i < 17; i++) {
        Unknown08[i] = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00206E30__10tCharModelf);
#ifdef SKIP_ASM
void tCharModel::func_00206E30(float scale)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].func_002054F0(scale);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00206EA0__10tCharModelP14cAIUnknown4838);
#ifdef SKIP_ASM
void tCharModel::func_00206EA0(cAIUnknown4838* textures)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].func_002055C0(textures);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00206F10__10tCharModelP14cAIUnknown4838);
#ifdef SKIP_ASM
void tCharModel::func_00206F10(cAIUnknown4838* textures)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].func_00205670(textures);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", __13cAIUnknown79C);
#ifdef SKIP_ASM
cAIUnknown79C::cAIUnknown79C() : Unknown20(0)
{
    Unknown3F14 = 0;
    Unknown3F18 = 0;
    Unknown3F1C = 0;
    Unknown3F20 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", _$_13cAIUnknown79C);
#ifdef SKIP_ASM
cAIUnknown79C::~cAIUnknown79C()
{
    func_002070A8();
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_002070A8__13cAIUnknown79C);
#ifdef SKIP_ASM
void cAIUnknown79C::func_002070A8()
{
    Unknown3F18 = 0;
    Unknown3F1C = 0;
    Unknown20 = 0;
    Unknown3F20 = 0;
    Unknown3F14 = 0;
    First.func_00203FA0();
    Second.func_00203FA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_002070E8__FP13cAIUnknown79C);
#ifdef SKIP_ASM
// Drops what the parts with ID 1 loaded, and all that is in the second block.
void func_002070E8(cAIUnknown79C* model)
{
    for (int i = 0; i < model->Unknown3F1C; i++) {
        cUnknown205018* part = model->Unknown3F18[i].getPart(1);
        if (part) {
            part->func_00205068();
        }
    }
    model->Unknown3F14 = 0;
    model->Unknown20 = 0;
    model->Second.func_00203FA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00207198);

INCLUDE_ASM("_Unknown/tu_002057A0", func_00207B58__13cAIUnknown79Ci);
#ifdef SKIP_ASM
void cAIUnknown79C::func_00207B58(int count)
{
    Unknown3F18 = reinterpret_cast<tCharModel*>(First.func_00203F60(count * sizeof(tCharModel)));
    for (int i = 0; i < count; i++) {
        tCharModel* model = new (&Unknown3F18[i]) tCharModel;
        model->Unknown58F4 = &First;
        model->Unknown58F8 = &Second;
    }
    Unknown3F1C = count;
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00207C30__13cAIUnknown79Ci);
#ifdef SKIP_ASM
// Draws a model from its parts' bones.
void cAIUnknown79C::func_00207C30(int index)
{
    int partOffsets[32];
    memset(partOffsets, 0, sizeof(partOffsets));
    int offset = 0;
    tCharModel* model = Unknown3F18;
    for (int i = 0; i < model->NumParts; i++) {
        cUnknown205018* part = &model->Parts[i];
        partOffsets[part->Header->Unknown4A] = offset;
        for (int j = 0; j < part->Header->Unknown42; j++) {
            D_00341FC0[offset + j] = Unknown3D80[offset + j] * part->Unknown08[j];
        }
        offset += part->Header->Unknown42;
    }
    D_00337C58->Unknown724->GenerateBlendedMatrices(D_00341FC0, partOffsets, Unknown3F18[index].BlendedMatrices,
                                                    Unknown3F18[index].NumBlendedMatrices, 0);
    D_00337C58->Unknown724->func_001DF478(&Unknown3F18[index], Unknown3D80);
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00207E50__13cAIUnknown79Ci);
#ifdef SKIP_ASM
// Has the graphics manager morph the parts that have targets.
void cAIUnknown79C::func_00207E50(int index)
{
    for (int i = 0; i < Unknown3F18[index].NumParts; i++) {
        cUnknown205018* part = &Unknown3F18[index].Parts[i];
        if (part->Header->Unknown48) {
            D_00337C58->Unknown724->func_001EA2E8(part, part->Unknown00->Unknown210);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00207F18__13cAIUnknown79CP13cPlayerShadowRC5tARGBT2);

INCLUDE_ASM("_Unknown/tu_002057A0", func_00208010__13cAIUnknown79Ci);
#ifdef SKIP_ASM
// Draws the most detailed model.
void cAIUnknown79C::func_00208010(int index)
{
    if (index == 0) {
        int partOffsets[32];
        memset(partOffsets, 0, sizeof(partOffsets));
        int offset = 0;
        tCharModel* model = Unknown3F18;
        model->Unknown58F0 = 0;
        for (int i = 0; i < model->NumParts; i++) {
            cUnknown205018* part = &model->Parts[i];
            partOffsets[part->Header->Unknown4A] = offset;
            for (int j = 0; j < part->Header->Unknown42; j++) {
                D_00341FC0[offset + j] = Unknown3D80[offset + j] * part->Unknown08[j];
            }
            offset += part->Header->Unknown42;
        }
        D_00337C58->Unknown724->GenerateBlendedMatrices(D_00341FC0, partOffsets, model->BlendedMatrices,
                                                        model->NumBlendedMatrices, 0);
        D_00337C58->Unknown724->func_001DF478(Unknown3F18, Unknown3D80);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00208220__13cAIUnknown79Cf);
#ifdef SKIP_ASM
void cAIUnknown79C::func_00208220(float value)
{
    for (int i = 0; i < 17; i++) {
        Unknown24[i].Unknown380 = value;
    }
    for (int i = 0; i < Unknown3F1C; i++) {
        Unknown3F18[i].func_00206E30(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_002082B8__13cAIUnknown79CP14cAIUnknown4838);
#ifdef SKIP_ASM
void cAIUnknown79C::func_002082B8(cAIUnknown4838* textures)
{
    for (int i = 0; i < Unknown3F1C; i++) {
        Unknown3F18[i].func_00206EA0(textures);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00208328__13cAIUnknown79CP14cAIUnknown4838);
#ifdef SKIP_ASM
void cAIUnknown79C::func_00208328(cAIUnknown4838* textures)
{
    for (int i = 0; i < Unknown3F1C; i++) {
        Unknown3F18[i].func_00206F10(textures);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00208398__13cAIUnknown79CiiP8t4Matrix);
#ifdef SKIP_ASM
t4Vector cAIUnknown79C::func_00208398(int part, int index, t4Matrix* matrices)
{
    return Unknown3CF8[part]->func_002059F8(index, matrices);
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_002083D8__13cAIUnknown79CP8t4Matrix);
#ifdef SKIP_ASM
void cAIUnknown79C::func_002083D8(t4Matrix* matrix)
{
    Unknown3CF8[1]->func_002057A0(-1, matrix);
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_002083E8__13cAIUnknown79CP8t4Matrix);
#ifdef SKIP_ASM
void cAIUnknown79C::func_002083E8(t4Matrix* matrix)
{
    Unknown3CF8[0]->func_002057A0(-1, matrix);
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_002083F8__13cAIUnknown79CP8t4MatrixPvT2);
#ifdef SKIP_ASM
void cAIUnknown79C::func_002083F8(t4Matrix* matrix, void* first, void* second)
{
    Unknown3CF8[0]->func_00205A78(matrix, first, second);
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00208400__13cAIUnknown79C);
#ifdef SKIP_ASM
// Poses the parts from the third on, whose joints hang on other parts'.
void cAIUnknown79C::func_00208400()
{
    for (int i = 2; i < 17; i++) {
        if (Unknown3CF8[i]) {
            Unknown3CF8[i]->func_00206818(Unknown3CF8);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", linkArchive__11cMdfArchivePC11tMdfArchive);
#ifdef SKIP_ASM
void cMdfArchive::linkArchive(const tMdfArchive* archive)
{
    const char* base = reinterpret_cast<const char*>(archive);
    ArchiveHeader = archive;
    ModelHeaders = reinterpret_cast<const tMdfModelHeader*>(base + archive->mHeaderOffset);
    Data = base + archive->mBodyOffset;
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", func_00208488__11cMdfArchivePCcP10tCharModel);
#ifdef SKIP_ASM
void cMdfArchive::func_00208488(const char* name, tCharModel* model)
{
    for (int i = 0; i < ArchiveHeader->mNumModels; i++) {
        const tUnknown205080Header* header = reinterpret_cast<const tUnknown205080Header*>(&ModelHeaders[i]);
        if (func_002FD398(header->Name, name, 15) == 0) {
            model->func_00206AC0(header, Data + header->Unknown10);
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002057A0", _GLOBAL_$I$D_003D2958);

INCLUDE_ASM("_Unknown/tu_002057A0", func_002085E8);

INCLUDE_ASM("_Unknown/tu_002057A0", func_00208628);

INCLUDE_ASM("_Unknown/tu_002057A0", func_00208658);

INCLUDE_ASM("_Unknown/tu_002057A0", func_00208698);
