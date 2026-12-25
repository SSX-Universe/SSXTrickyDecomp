#include "common.h"

#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "intersect/tree.h"
#include "bx/appman.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "object/objunknown346488.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "main/courseresolve_ps2.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "ai/ai.h"
#include "main/memcard.h"
#include "render/lightmangeneric.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate.h"
#include "render/ps2graphicsman.h"
#include "ui/basiccolours.h"
#include "ui/overlaycolours.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "shape.h"
#include "intersect/worldinttypes.h"
#include "util/loadstep.h"
#include "ai/aiworld.h"
#include "path/pathsys.h"
#include "sound/icepick/worldsound.h"
#include "util/courseresolve.h"
#include <stdio.h>
#include <string.h>

// Descriptive name: makes a texture of every image in a shape file.
int loadShapeTextures(cCourseRefMan* man, const char* name, int** textures);
// Descriptive name: loads the course's textures and puts them into the materials and patches.
void loadCourseTextures(cCourseRefMan* man, const char* name);
// Descriptive name: loads the course's lightmaps and puts them into the patches.
void loadLightmaps(cCourseRefMan* man, const char* name);
int func_002609A8();
// Descriptive name: Loads a course's script file.
void loadCourseScripts(cCourseData* obj, const char* name);
// Descriptive name: Frees the course's scripts, polygon models and sphere trees.
void freeCourseScripts(cCourseData* obj);

#endif

#include "render/ps2graphicsman.h"
#include "world/coursedata.h"

// A reflection texture of a course in data/textures/specmap.ssh (descriptive name). Size 0xC.
struct tSpecularMap {
    /* 0x0 */ char Name[8];
    /* 0x8 */ eGMTexLockType LockType;
};

#ifdef SKIP_ASM
// Descriptive name: two reflection textures for each course, a specular map and an environment map.
extern tSpecularMap kSpecularMaps[24];

// The head of a packed collision mesh; its faces, vertices and normals follow (descriptive name).
struct tPackedMesh {
    /* 0x0 */ int NumFaces;
    /* 0x4 */ int NumVertices;
    /* 0x8 */ int Padding; // bytes between the faces and the vertices
};
#endif

INCLUDE_ASM("world/coursedata", __15cPatchGroupList);
#ifdef SKIP_ASM
cPatchGroupList::cPatchGroupList()
{
    clear();
}
#endif

INCLUDE_ASM("world/coursedata", clear__15cPatchGroupList);
#ifdef SKIP_ASM
void cPatchGroupList::clear()
{
    for (int i = 0; i < MAX_GROUPS_IN_VIEW; i++) {
        Groups[i] = 0;
    }
    Count = 0;
}
#endif

INCLUDE_ASM("world/coursedata", getGroup__15cPatchGroupListi);
#ifdef SKIP_ASM
tPS2TGroup* cPatchGroupList::getGroup(int index)
{
    return Groups[index];
}
#endif

INCLUDE_ASM("world/coursedata", addGroup__15cPatchGroupListP10tPS2TGroup);
#ifdef SKIP_ASM
void cPatchGroupList::addGroup(tPS2TGroup* group)
{
    Groups[Count++] = group;
}
#endif

INCLUDE_ASM("world/coursedata", __11cCourseData);
#ifdef SKIP_ASM
cCourseData::cCourseData()
{
    Scripts = 0;
    UnknownAC8 = 0;
    for (int i = 0; i < 512; i++) {
        Unknown2C8[i] = -1;
    }
    Resolver.unknownInit();
}
#endif

INCLUDE_ASM("world/coursedata", _$_11cCourseData);
#ifdef SKIP_ASM
cCourseData::~cCourseData()
{
    Resolver.unknownPurge();
}
#endif

INCLUDE_RODATA("world/coursedata", D_003A7B50);

INCLUDE_RODATA("world/coursedata", kPolyModelExtension);
#ifdef SKIP_ASM
extern const char kPolyModelExtension[] = ".pbd"; // the extension of the model files, util/courseresolve uses it too
// Descriptive names: the version of the model files, the first three bytes of a tResolveFile. No code reads the constants.
extern const char kModelVersionMajor = 0x00;
extern const char kModelVersionMinor = 0x15;
extern const char kModelVersionPatch = 0x10;

// The extensions of a course's other files (descriptive names).
static const char kGroupExtension[] = ".ltg";
static const char kScriptExtension[] = ".ssf";
static const char kPathExtension[] = ".aip";
static const char kShowoffPathExtension[] = ".sop";
static const char kAudioExtension[] = ".adl";
#endif

INCLUDE_ASM("world/coursedata", loadCourse__FP11cCourseDatai);
#ifdef SKIP_ASM
// 98.0%, see doc/problematic_functions.md
void loadCourse(cCourseData* obj, int course)
{
    char groupFile[0x80];
    char courseFile[0x80];
    char textureFile[0x80];
    char scriptFile[0x80];
    char pathFile[0x80];
    char audioFile[0x80];
    char lightmapFile[0x80];
    char lightmapName[0x80];

    // The names of the steps 8 and 13 aren't in the game.
    markLoadStep("InitMap0");
    obj->clearGroups();
    obj->UnknownAC8 = 0;
    for (int i = 0; i < 512; i++) {
        obj->Unknown2C8[i] = -1;
    }

    int numSlots = 40; // patches in the forward difference cache
    if (course == COURSE_FRONT_END) {
        numSlots = 1;
    } else {
        switch (gGameData.Roster.Course) {
        case kVenueSnowdream:
        case kVenuePipedream:
        case kVenueUntracked:
        case kVenueTokyoMegaplex:
        case kVenueTrickTutorial:
            numSlots = 80;
            break;
        case kVenueElysiumAlps:
        case kVenueMesablanca:
        case kVenueMerquryCity:
        case kVenueAlohaIceJam:
        case kVenueBigAirDome:
            break;
        }
    }

    markLoadStep("InitMap1");
    cPS2GraphicsMan* graphicsMan = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    // The course's two reflection textures: a specular map and an environment map. The effects' own stand in for a missing one.
    int map;
    switch (course == COURSE_FRONT_END ? kVenueFe : gGameData.Roster.Course) {
    case kVenueGaribaldi:
        map = 0;
        break;
    case kVenueSnowdream:
        map = 1;
        break;
    case kVenueElysiumAlps:
        map = 2;
        break;
    case kVenueMesablanca:
        map = 3;
        break;
    case kVenueMerquryCity:
        map = 4;
        break;
    case kVenueAlohaIceJam:
        map = 5;
        break;
    case kVenuePipedream:
        map = 6;
        break;
    case kVenueUntracked:
        map = 7;
        break;
    case kVenueTokyoMegaplex:
        map = 8;
        break;
    case kVenueTrickTutorial:
        map = 9;
        break;
    case kVenueAlaska:
        map = 10;
        break;
    case kVenueBigAirDome:
    case kVenueFe:
    default:
        map = 11;
        break;
    }
    void* maps = REAL__loadfileadr_("data/textures/specmap.ssh", MEMF_FROMTOP);
    int specular;
    SHAPE* shape = SHAPE_locatez(maps, kSpecularMaps[map * 2].Name);
    if (!shape) {
        specular = cAppMan::TheAppMan->EffectsLoader->Textures[FXTEX_SPEC];
    } else {
        specular = graphicsMan->AddTexture(shape, kSpecularMaps[map * 2].Name, kSpecularMaps[map * 2].LockType);
    }
    int environment;
    shape = SHAPE_locatez(maps, kSpecularMaps[map * 2 + 1].Name);
    if (!shape) {
        environment = cAppMan::TheAppMan->EffectsLoader->Textures[FXTEX_ENVR];
    } else {
        environment = graphicsMan->AddTexture(shape, kSpecularMaps[map * 2 + 1].Name,
                                              kSpecularMaps[map * 2 + 1].LockType);
    }
    REAL__MEM_free(maps);
    graphicsMan->EnvMapTexture2 = environment;
    graphicsMan->EnvMapTexture = specular;

    // The names of the course's files.
    const char* name = "ssxfe";
    if (course != COURSE_FRONT_END) {
        name = getModelEntryName(&cAppMan::TheAppMan->ModelNames, course);
    }
    markLoadStep("InitMap2");
    if (gGameData.Roster.Mode == kGameModePracticeShowoff || gGameData.Roster.Mode == kGameModeCircuitShowoff) {
        sprintf(pathFile, "|data/models/%s%s", name, kShowoffPathExtension);
    } else {
        sprintf(pathFile, "|data/models/%s%s", name, kPathExtension);
    }
    sprintf(groupFile, "|data/models/%s%s", name, kGroupExtension);
    sprintf(courseFile, "|data/models/%s%s", name, kPolyModelExtension);
    sprintf(textureFile, "|data/models/%s%s", name, ".ssh");
    sprintf(scriptFile, "|data/models/%s%s", name, kScriptExtension);
    sprintf(audioFile, "|data/models/%s%s", name, kAudioExtension);
    markLoadStep("InitMap3");
    // The light maps' name has at most eight characters.
    if (libc__strlen(name) < 7) {
        sprintf(lightmapName, "%s_L", name);
    } else {
        sprintf(lightmapName, "%s", name);
        lightmapName[6] = '_';
        lightmapName[7] = 'L';
        lightmapName[8] = 0;
    }
    sprintf(lightmapFile, "|data/models/%s%s", lightmapName, ".ssh");

    markLoadStep("InitMap4");
    // Load the files and turn the offsets in them into pointers.
    obj->FwdDiffCache.Init(numSlots);
    markLoadStep("InitMap5");
    tPS2TGroupData* groups = static_cast<tPS2TGroupData*>(FILE_loadpack(groupFile, 0));
    tResolveFile* file = static_cast<tResolveFile*>(FILE_loadpack(courseFile, 0));
    markLoadStep("InitMap6");
    int error = reinterpret_cast<cCourseResolve*>(obj)->ResolveData_(groups, file);
    markLoadStep("InitMap7");
    loadCourseScripts(obj, scriptFile);
    if (!error) {
        ResolveDataDMA(reinterpret_cast<cCourseResolve*>(obj), reinterpret_cast<tResolveFile*>(file));
    }
    markLoadStep("InitMap9");
    loadCourseTextures(&obj->Resolver.RefMan, textureFile);
    markLoadStep("InitMap10");
    loadLightmaps(&obj->Resolver.RefMan, lightmapFile);
    markLoadStep("InitMap11");
    gCourseResolver.init();
    if (course != COURSE_FRONT_END) {
        gCourseResolver.loadCourse(gGameData.Roster.Course);
    }
    markLoadStep("InitMap12");
    cLightMan::TheLightMan->Init(file->NumLights);
    cLightMan::TheLightMan->CreateLights(file->Lights, file->NumLights, 0);

    if (course != COURSE_FRONT_END) {
        gPaths.loadPaths(pathFile);
        obj->WorldSound = new ("cWorldSound", 0) cWorldSound(false);
        obj->WorldSound->InitWorldAudioFile(audioFile);
    } else {
        // Every instance of the front end's scene is drawn with its group, which is active.
        for (int i = 0; i < gCourseData.Resolver.RefMan.Table->NumTGroups; i++) {
            tPS2TGroup* group;
            if (i == GROUP_NONE) {
                group = 0;
            } else {
                group = gCourseData.Resolver.RefMan.Table->TGroups[i].Group;
            }
            if (group) {
                tPS2INode* inodes = group->Nodes;
                for (int j = 0; j < gCourseData.Resolver.RefMan.Table->NumINodes; j++) {
                    tPS2INode* inode = &inodes[j];
                    if (inode) {
                        tInstanceRecord** refs = inode->Models;
                        for (int k = 0; k < inode->NumModelsAndGemsInside; k++, refs++) {
                            tInstanceRecord* inst = *refs;
                            inst->m_iFlags &= INST_START_FLAGS;
                            inst->m_iFlags |= inst->m_iFlags >> 16;
                            inst->m_iFlags |= INST_GROUP_ACTIVE | INST_DRAWN_BY_COURSE;
                            inst->m_iFlags <<= 16;
                            inst->m_iFlags &= INST_START_FLAGS;
                            inst->m_iFlags |= inst->m_iFlags >> 16;
                            inst->m_iFlags |= INST_DRAWN_BY_COURSE;
                        }
                    }
                }
            }
        }
    }
    markLoadStep("InitMap14");
    cUVScrollNode::clearUVScrollModels();
    markLoadStep("InitMap15");
}
#endif

INCLUDE_ASM("world/coursedata", freeCourse__FP11cCourseDatai);
#ifdef SKIP_ASM
void freeCourse(cCourseData* obj, int keepPaths)
{
    cLightMan::TheLightMan->Purge();
    if (!keepPaths) {
        gPaths.purgePaths();
        obj->WorldSound->PurgeWorldAudioFile();
        delete obj->WorldSound;
    }
    for (int i = 0; i < 512; i++) {
        obj->Unknown2C8[i] = -1;
    }
    gCourseResolver.freeAll();
    char* table = reinterpret_cast<char*>(obj->Resolver.RefMan.Table);
    char* header = reinterpret_cast<char*>(obj->Resolver.RefMan.Header);
    delete[] table;
    delete[] header;
    reinterpret_cast<cCourseResolve*>(obj)->InitCopy2_();
    obj->FwdDiffCache.release();
    freeCourseScripts(obj);
}
#endif

INCLUDE_ASM("world/coursedata", loadCourseScripts__FP11cCourseDataPCc);
#ifdef SKIP_ASM
// The packed sphere trees and collision meshes of one list of the course's script file.
// Descriptive names, both. loadCourseScripts doesn't match with the element indexed in place.
inline tPackedModels* getSphereTreeList(const tCourseScripts* scripts, int index)
{
    return &scripts->SphereTreeLists[index];
}

inline tPackedModels* getPolyModelList(const tCourseScripts* scripts, int index)
{
    return &scripts->PolyModelLists[index];
}

// Loads the course's script file: the instances' and rails' flags, the scripts, the sphere trees and collision meshes.
void loadCourseScripts(cCourseData* obj, const char* name)
{
    // Descriptive name: what an instance has when the course has no script file.
    static tInstanceScripts gDefaultInstanceScripts;
    MEM_fill(&gDefaultInstanceScripts, 0, sizeof(tInstanceScripts));
    gDefaultInstanceScripts.Mass = 1000.0f;
    gDefaultInstanceScripts.Elasticity = 0.5f;
    gDefaultInstanceScripts.Index = -1;
    gDefaultInstanceScripts.ModelIndex = -1;
    gDefaultInstanceScripts.Flags |= INST_VISIBLE;
    gDefaultInstanceScripts.Flags &= ~INST_DRAWN_BY_NODE;
    gDefaultInstanceScripts.Flags |= INST_DRAWN_BY_COURSE;
    gDefaultInstanceScripts.Flags <<= 16;
    gDefaultInstanceScripts.SurfaceType = eST_Undefined;

    int i;
    tInstanceRecord* inst;
    int numInstances = obj->Resolver.RefMan.Header->NumInstances;
    for (i = 0; i < numInstances; i++) {
        inst = obj->Resolver.RefMan.getInstance(i);
        inst->Scripts = &gDefaultInstanceScripts;
        inst->m_iFlags = gDefaultInstanceScripts.Flags;
    }
    if (!FILE_exists(name)) {
        return;
    }
    obj->Scripts = static_cast<tCourseScripts*>(FILE_loadpack(name, 0));
    // Not a file of this course and this version of the format.
    if (obj->Scripts->Version != 0x1500 || obj->Scripts->NumInstances != obj->Resolver.RefMan.Header->NumInstances) {
        delete[] reinterpret_cast<char*>(obj->Scripts);
        obj->Scripts = 0;
        return;
    }

    // Turn the offsets in the file into pointers.
    obj->Scripts->NamedScriptsOffset = reinterpret_cast<int>(obj->Scripts) + obj->Scripts->NamedScriptsOffset;
    obj->Scripts->IndicesOffset = reinterpret_cast<int>(obj->Scripts) + obj->Scripts->IndicesOffset;
    obj->Scripts->SphereTreeListsOffset = reinterpret_cast<int>(obj->Scripts) + obj->Scripts->SphereTreeListsOffset;
    obj->Scripts->PolyModelListsOffset = reinterpret_cast<int>(obj->Scripts) + obj->Scripts->PolyModelListsOffset;
    obj->Scripts->ScriptsOffset = reinterpret_cast<int>(obj->Scripts) + obj->Scripts->ScriptsOffset;
    obj->Scripts->InstanceScriptsOffset = reinterpret_cast<int>(obj->Scripts) + obj->Scripts->InstanceScriptsOffset;
    obj->Scripts->InstanceIndicesOffset = reinterpret_cast<int>(obj->Scripts) + obj->Scripts->InstanceIndicesOffset;
    obj->Scripts->RailsOffset = reinterpret_cast<int>(obj->Scripts) + obj->Scripts->RailsOffset;
    int commands = reinterpret_cast<int>(obj->Scripts->Scripts + obj->Scripts->NumScripts);
    for (i = 0; i < obj->Scripts->NumScripts; i++) {
        tScriptData* script = &obj->Scripts->Scripts[i];
        script->CommandsOffset = commands + script->CommandsOffset;
    }
    commands = reinterpret_cast<int>(obj->Scripts->Scripts + obj->Scripts->NumScripts);
    for (i = 0; i < obj->Scripts->NumNamedScripts; i++) {
        tScriptData* script = &obj->Scripts->NamedScripts[i].Script;
        script->CommandsOffset = commands + script->CommandsOffset;
    }

    // Give each instance its scripts and flags, and each rail its surface and flags.
    int* index = obj->Scripts->InstanceIndices;
    for (i = 0; i < numInstances; i++) {
        inst = obj->Resolver.RefMan.getInstance(i);
        tInstanceScripts* scripts = &obj->Scripts->InstanceScripts[*index++];
        inst->Scripts = scripts;
        inst->m_iFlags = scripts->Flags;
        if ((inst->m_iFlags >> INST_START_SHIFT) & INST_SPLIT_CHAIN) {
            inst->m_Model->Flags |= MODEL_SPLIT_CHAIN;
        }
        // The original has this twice.
        if ((inst->m_iFlags >> INST_START_SHIFT) & INST_SPLIT_CHAIN) {
            inst->m_Model->Flags |= MODEL_SPLIT_CHAIN;
        }
    }

    int numRails = obj->Scripts->NumRails;
    for (i = 0; i < numRails; i++) {
        tSplineRecord* rail = obj->Resolver.RefMan.getSpline(i);
        tRailScript script = obj->Scripts->Rails[i];
        rail->m_eSurfaceType = script.SurfaceType;
        rail->m_iFlags = (script.Flags & RAIL_START_FLAGS) | (script.Flags >> RAIL_START_SHIFT);
    }

    // Load the sphere trees: one array for all of them, and for each list the part of it that is its own.
    int numLists = obj->Scripts->NumSphereTreeLists;
    if (numLists > 0) {
        obj->SphereTrees = new ("SphereTrees", 0) tSphereTreeList[numLists];
        SphereTreeBufCache cache;
        cache.initCache(10, 4, 2, 5);
        int id = 0;
        int count = 0;
        for (i = 0; i < obj->Scripts->NumSphereTreeLists; i++) {
            count += getSphereTreeList(obj->Scripts, i)->Count;
        }
        obj->AllSphereTrees = new ("SphereTrees", 0) bxSphereTree[count];
        int first = 0;
        for (i = 0; i < obj->Scripts->NumSphereTreeLists; i++) {
            tPackedModels* packed = getSphereTreeList(obj->Scripts, i);
            tSphereTreeList* list = &obj->SphereTrees[i];
            list->Trees = &obj->AllSphereTrees[first];
            list->Count = packed->Count;
            first += list->Count;
            packed->DataOffset = reinterpret_cast<int>(obj->Scripts) + packed->DataOffset;
            unsigned char* data = reinterpret_cast<unsigned char*>(packed->Data);
            for (int j = 0; j < list->Count; j++) {
                data += list->Trees[j].Load(data, id++);
            }
        }
    }

    // The collision meshes in the same way. A mesh points into the file.
    int numModels = obj->Scripts->NumPolyModelLists;
    if (numModels > 0) {
        obj->PolyModelMeshes = new ("Poly Models", 0) tPolyModelMeshList[numModels];
        int k;
        int count = 0;
        for (k = 0; k < obj->Scripts->NumPolyModelLists; k++) {
            count += getPolyModelList(obj->Scripts, k)->Count;
        }
        obj->AllPolyModelMeshes = new ("Poly Models", 0) tPolyModelMesh[count];
        int first = 0;
        for (k = 0; k < obj->Scripts->NumPolyModelLists; k++) {
            tPackedModels* packed = getPolyModelList(obj->Scripts, k);
            tPolyModelMeshList* list = &obj->PolyModelMeshes[k];
            list->Meshes = &obj->AllPolyModelMeshes[first];
            list->Count = packed->Count;
            first += list->Count;
            packed->DataOffset = reinterpret_cast<int>(obj->Scripts) + packed->DataOffset;
            char* data = packed->Data;
            for (int j = 0; j < list->Count; j++) {
                tPolyModelMesh* mesh = &list->Meshes[j];
                tPackedMesh* head = reinterpret_cast<tPackedMesh*>(data);
                int numFaces = head->NumFaces;
                int numVertices = head->NumVertices;
                int padding = head->Padding; // the match needs it read here
                data += sizeof(tPackedMesh);
                mesh->NumFaces = numFaces;
                mesh->NumVertices = numVertices;
                mesh->Face = reinterpret_cast<int(*)[3]>(data);
                // One step for both doesn't match.
                data += numFaces * sizeof(int[3]);
                data += padding;
                mesh->Vertex = reinterpret_cast<t4Vector*>(data);
                data += numVertices * sizeof(t4Vector);
                mesh->Normal = reinterpret_cast<t4Vector*>(data);
                data += numFaces * sizeof(t4Vector);
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", freeCourseScripts__FP11cCourseData);
#ifdef SKIP_ASM
// Frees what loadCourseScripts loaded.
void freeCourseScripts(cCourseData* obj)
{
    if (obj->Scripts) {
        delete[] reinterpret_cast<char*>(obj->Scripts);
        obj->Scripts = 0;
    }
    if (obj->PolyModelMeshes) {
        delete[] obj->PolyModelMeshes;
        obj->PolyModelMeshes = 0;
    }
    if (obj->SphereTrees) {
        delete[] obj->SphereTrees;
        obj->SphereTrees = 0;
    }
    if (obj->AllPolyModelMeshes) {
        delete[] obj->AllPolyModelMeshes;
        obj->AllPolyModelMeshes = 0;
    }
    if (obj->AllSphereTrees) {
        delete[] obj->AllSphereTrees;
        obj->AllSphereTrees = 0;
    }
    SphereTreeBufCache cache;
    cache.purgeCache();
}
#endif

INCLUDE_ASM("world/coursedata", getWScriptHeaderId__FP11cCourseDataP15tInstanceRecordi);
#ifdef SKIP_ASM
int getWScriptHeaderId(cCourseData* course, tInstanceRecord* inst, int index)
{
    if (!inst->Scripts) {
        return -1;
    }
    tCourseScripts* scripts = course->Scripts;
    int row = inst->Scripts->Index;
    if (!scripts || row < 0) {
        return -1;
    }
    return scripts->Indices[row].Scripts[index];
}
#endif

INCLUDE_ASM("world/coursedata", getWScriptScript__FP11cCourseDatai);
#ifdef SKIP_ASM
tScriptData* getWScriptScript(cCourseData* course, int script)
{
    tCourseScripts* scripts = course->Scripts;
    return &scripts->Scripts[script];
}
#endif

INCLUDE_ASM("world/coursedata", activateGroup__FP13cCourseRefManPv);
#ifdef SKIP_ASM
// man is the first member of the course data (cCourseData::Resolver, cCourseResolve_Common::RefMan), so its address is the
// course data's too: the casts to cCourseData below rely on that.
void activateGroup(cCourseRefMan* man, void* object)
{
    tPS2TGroup* group = static_cast<tPS2TGroup*>(object);
    for (int i = 0; i < man->Table->NumINodes; i++) {
        tPS2INode* inode = &group->Nodes[i];
        if (inode->NumModelsAndGemsInside) {
            tInstanceRecord** refs = inode->Models;
            int count = inode->NumModelsInside;
            if (gGameData.Roster.getMode() == kGameModePracticeShowoff || gGameData.Roster.getMode() == kGameModeCircuitShowoff) {
                count = inode->NumModelsAndGemsInside;
            }
            for (int j = 0; j < count; j++, refs++) {
                tInstanceRecord* inst = *refs;
                inst->m_iFlags |= INST_GROUP_ACTIVE;
                if (inst->m_pActiveNode) {
                    if (inst->m_pActiveNode->isIdle() && inst->m_pActiveNode->canWakeUp()) {
                        inst->m_pActiveNode->wakeUp();
                    }
                } else {
                    int script = getWScriptHeaderId(reinterpret_cast<cCourseData*>(man), inst, kInstanceScript_OnFocus);
                    if (script != -1) {
                        cScriptNode::startScript(script, inst);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", markGroupActive__FP13cCourseRefManPv);
#ifdef SKIP_ASM
// 56.3%, see doc/problematic_functions.md
void markGroupActive(cCourseRefMan* man, void* object)
{
    tPS2TGroup* group = static_cast<tPS2TGroup*>(object);
    tPS2TGroupData* table = man->Table;
    tPS2INode* inodes = group->Nodes;
    for (int i = 0; i < table->NumINodes; i++) {
        tPS2INode* inode = &inodes[i];
        if (inode->NumModelsAndGemsInside) {
            tInstanceRecord** inst = inode->Models;
            int count = inode->NumModelsInside;
            if (gGameData.Roster.Mode == kGameModePracticeShowoff || gGameData.Roster.Mode == kGameModeCircuitShowoff) {
                count = inode->NumModelsAndGemsInside;
            }
            for (int j = 0; j < count; j++) {
                (*inst)->m_iFlags |= INST_GROUP_ACTIVE;
                inst++;
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", deactivateGroup__FP13cCourseRefManPv);
#ifdef SKIP_ASM
void deactivateGroup(cCourseRefMan* man, void* object)
{
    tPS2TGroup* group = static_cast<tPS2TGroup*>(object);
    for (int i = 0; i < man->Table->NumINodes; i++) {
        tPS2INode* inode = &group->Nodes[i];
        if (inode->NumModelsAndGemsInside) {
            tInstanceRecord** refs = inode->Models;
            int count = inode->NumModelsInside;
            if (gGameData.Roster.getMode() == kGameModePracticeShowoff || gGameData.Roster.getMode() == kGameModeCircuitShowoff) {
                count = inode->NumModelsAndGemsInside;
            }
            for (int j = 0; j < count; j++, refs++) {
                tInstanceRecord* inst = *refs;
                inst->m_iFlags &= ~INST_GROUP_ACTIVE;
                if (inst->m_pActiveNode && inst->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
                    continue;
                }
                int script = getWScriptHeaderId(reinterpret_cast<cCourseData*>(man), inst, kInstanceScript_OnLoseFocus);
                if (script != -1) {
                    cScriptNode::startScript(script, inst);
                } else if (inst->m_pActiveNode) {
                    inst->m_pActiveNode->loseFocus();
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", listGroupsNear__FP11cCourseDataPC11cRenderViewi);
#ifdef SKIP_ASM
// Descriptive name: a value kept inside a range.
inline int clampCell(int value, int low, int high)
{
    return value < low ? low : high < value ? high : value;
}

// Lists the groups that are at most distance groups away from the view's, along both axes.
void listGroupsNear(cCourseData* courseData, const cRenderView* view, int distance)
{
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    int maxX = 0;
    int maxY = 0;
    courseData->clearGroups();
    tPS2TGroupData* table = gCourseData.Resolver.RefMan.Table;
    float viewX = view->Position.Vector.X;
    float viewY = view->Position.Vector.Y;
    int x = EA::Math::floatToInt((viewX - table->BBoxMin[0] + table->TGroupSize) / table->TGroupSize) - 1;
    int y = EA::Math::floatToInt((viewY - table->BBoxMin[1] + table->TGroupSize) / table->TGroupSize) - 1;
    int lowX = x - distance;
    if (lowX >= minX) {
        lowX = minX;
    }
    minY = minY <? y - distance;
    maxX = maxX >? x + distance;
    maxY = maxY >? y + distance;
    minX = lowX >? 0;
    minY = minY >? 0;
    maxX = maxX <? table->TGroupWidth - 1;
    maxY = maxY <? table->TGroupHeigth - 1;
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            tPS2TGroup* group =
                courseData->Resolver.RefMan.Table
                    ->TGroups[clampCell(i, 0, courseData->Resolver.RefMan.Table->TGroupWidth - 1) +
                              clampCell(j, 0, courseData->Resolver.RefMan.Table->TGroupHeigth - 1) *
                                  courseData->Resolver.RefMan.Table->TGroupWidth]
                    .Group;
            if (group) {
                courseData->addGroup(group);
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", clipGroups__FP11cCourseDataPC11cRenderViewf);
#ifdef SKIP_ASM
// Clips the listed groups, and the nodes of a group that is partly in view, against the view. farZ isn't used.
void clipGroups(cCourseData* courseData, const cRenderView* view, float farZ)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    tPS2TGroup* group;
    for (int i = 0; i < MAX_GROUPS_IN_VIEW && (group = courseData->GroupsInView.getGroup(i)) != 0; i++) {
        t4Vector min;
        t4Vector max;
        min = t4Vector(group->BBoxMin[0], group->BBoxMin[1], group->BBoxMin[2], 1.0f);
        max = t4Vector(group->BBoxMax[0], group->BBoxMax[1], group->BBoxMax[2], 1.0f);
        int clip = graphics->ClipBoxToView(min, max);
        group->NodesInView = 0;
        group->NodesWhollyInView = 0;
        switch (clip) {
        case GM_CLIPCODE_INSIDE:
            group->NodesWhollyInView = group->NodesInView = -1;
            break;
        case GM_CLIPCODE_OUTSIDE:
            break;
        case GM_CLIPCODE_CROSSING:
            for (int j = 0; j < gCourseData.Resolver.RefMan.Table->NumINodes; j++) {
                tPS2INode* inode = &group->Nodes[j];
                if (!inode->isEmpty()) {
                    t4Vector nodeMin(*reinterpret_cast<const t3Vector*>(inode->BBoxMin), 1.0f);
                    t4Vector nodeMax(*reinterpret_cast<const t3Vector*>(inode->BBoxMax), 1.0f);
                    switch (graphics->ClipBoxToView(nodeMin, nodeMax)) {
                    case GM_CLIPCODE_INSIDE:
                        group->NodesInView |= 1 << j;
                        group->NodesWhollyInView |= 1 << j;
                        break;
                    case GM_CLIPCODE_OUTSIDE:
                        break;
                    case GM_CLIPCODE_CROSSING:
                        group->NodesInView |= 1 << j;
                        break;
                    }
                }
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", loadCourseTextures__FP13cCourseRefManPCc);
#ifdef SKIP_ASM
void loadCourseTextures(cCourseRefMan* man, const char* name)
{
    int* textures;
    loadShapeTextures(man, name, &textures);
    int count = man->Header->NumMaterials;
    for (int i = 0; i < count; i++) {
        tMaterialRecord* material = man->getMaterial(i);
        for (int j = 0; j < 4; j++) {
            if (material->Textures[j] >= 0) {
                material->Textures[j] = textures[material->Textures[j]];
            }
        }
        tTextureList* flip = material->TextureFlipList;
        if (flip) {
            int* texture = flip->Textures;
            for (int k = 0; k < flip->Count; k++) {
                *texture = textures[*texture];
                texture++;
            }
            material->Textures[0] = flip->Textures[0];
        }
    }
    int patches = man->Header->NumPatches;
    for (int n = 0; n < patches; n++) {
        tPatchRecord* patch = man->getPatch(n);
        for (int m = 0; m < 4; m++) {
            // The flags have three bits for each texture that say what it is.
            if (patch->m_sTextures[m] >= 0 && ((patch->m_iFlags >> (m * 3)) & 7) == PATCH_TEXTURE_BASE) {
                patch->m_sTextures[m] = textures[patch->m_sTextures[m]];
            }
        }
    }
    delete[] textures;
}
#endif

INCLUDE_ASM("world/coursedata", loadLightmaps__FP13cCourseRefManPCc);
#ifdef SKIP_ASM
void loadLightmaps(cCourseRefMan* man, const char* name)
{
    int* textures;
    bool loaded = loadShapeTextures(man, name, &textures) != 0;
    int count = man->Header->NumPatches;
    for (int i = 0; i < count; i++) {
        tPatchRecord* patch = man->getPatch(i);
        for (int j = 0; j < 4; j++) {
            if (patch->m_sTextures[j] >= 0 && ((patch->m_iFlags >> (j * 3)) & 7) == PATCH_TEXTURE_LIGHTMAP) {
                if (loaded) {
                    patch->m_sTextures[j] = textures[patch->m_sTextures[j]];
                } else {
                    patch->m_sTextures[j] = -1;
                }
            }
        }
    }
    if (loaded) {
        delete[] textures;
    }
}
#endif

// Empty; nothing calls it.
void func_002609A0()
{
}

INCLUDE_ASM("world/coursedata", func_002609A8__Fv);
#ifdef SKIP_ASM
// Nothing calls it.
int func_002609A8()
{
    return 0;
}
#endif

INCLUDE_ASM("world/coursedata", getRail__FP13cCourseRefMani);
#ifdef SKIP_ASM
tSplineRecord* getRail(cCourseRefMan* man, int id)
{
    return man->getSpline(id);
}
#endif

INCLUDE_ASM("world/coursedata", loadShapeTextures__FP13cCourseRefManPCcPPi);
#ifdef SKIP_ASM
int loadShapeTextures(cCourseRefMan* man, const char* name, int** textures)
{
    if (!FILE_exists(name)) {
        return 0;
    }
    SHAPEFILE* file = static_cast<SHAPEFILE*>(FILE_loadpack(name, MEMF_FROMTOP));
    int* ids = new ("texidmap", MEMF_FROMTOP) int[file->num];
    for (int i = 0; i < file->num; i++) {
        char shapeName[5];
        memset(shapeName, 0, sizeof(shapeName));
        SHAPE_name(file, i, shapeName);
        SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(file, i));
        if (shape) {
            ids[i] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "wrld", GM_TEXTYPE_DYNAMIC);
        }
    }
    REAL__MEM_free(file);
    *textures = ids;
    return 1;
}
#endif

INCLUDE_ASM("world/coursedata", getINodeAt__11cCourseDataRC8t4VectorPiT2);
#ifdef SKIP_ASM
tPS2INode* cCourseData::getINodeAt(const t4Vector& position, int* x, int* y)
{
    tPS2TGroupData* table = Resolver.RefMan.Table;
    if (!table) {
        return 0;
    }
    int nodeSize = static_cast<int>(table->TGroupSize / table->INodeWide);
    *x = static_cast<int>((position.Vector.X - table->BBoxMin[0]) / nodeSize);
    *y = static_cast<int>((position.Vector.Y - table->BBoxMin[1]) / nodeSize);
    return getINode(*x, *y);
}
#endif

INCLUDE_ASM("world/coursedata", getINode__11cCourseDataii);
#ifdef SKIP_ASM
tPS2INode* cCourseData::getINode(int x, int y)
{
    if (x < 0 || x >= Resolver.RefMan.Table->TGroupWidth * Resolver.RefMan.Table->INodeWide || !Resolver.RefMan.Table || y < 0 ||
        y >= Resolver.RefMan.Table->TGroupHeigth * Resolver.RefMan.Table->INodeWide) {
        return 0;
    }
    int groupX = x / Resolver.RefMan.Table->INodeWide;
    int groupY = y / Resolver.RefMan.Table->INodeWide;
    int index = clampCell(groupX, 0, Resolver.RefMan.Table->TGroupWidth - 1) +
                clampCell(groupY, 0, Resolver.RefMan.Table->TGroupHeigth - 1) * Resolver.RefMan.Table->TGroupWidth;
    tPS2TGroup* group = Resolver.RefMan.Table->TGroups[index].Group;
    if (!group) {
        return 0;
    }
    return &group->Nodes[(y - groupY * Resolver.RefMan.Table->INodeWide) * Resolver.RefMan.Table->INodeWide +
                                   (x - groupX * Resolver.RefMan.Table->INodeWide)];
}
#endif

INCLUDE_ASM("world/coursedata", getSphereTreeInfo__11cCourseDataPC15tInstanceRecord);
#ifdef SKIP_ASM
tSphereTreeList* cCourseData::getSphereTreeInfo(const tInstanceRecord* inst)
{
    return &SphereTrees[inst->Scripts->ModelIndex];
}
#endif

INCLUDE_ASM("world/coursedata", getGroupPatch__FP13cCourseRefManiii);
#ifdef SKIP_ASM
// 83.1%, see doc/problematic_functions.md
tPatchRecord* getGroupPatch(cCourseRefMan* man, int group, int node, int patch)
{
    if (group == GROUP_NONE) {
        return 0;
    }
    tPS2TGroup* entry = man->Table->TGroups[group].Group;
    tPS2INode* inode = &entry->INodes[node];
    return inode->Patches[patch].Pointer;
}
#endif

INCLUDE_ASM("world/coursedata", func_00260D00__Fv);
#ifdef SKIP_ASM
// Nothing calls it.
int func_00260D00()
{
    return 0;
}
#endif

INCLUDE_ASM("world/coursedata", getINodeInGroup__11cCourseDataPC10tPS2TGroupff);
#ifdef SKIP_ASM
tPS2INode* cCourseData::getINodeInGroup(const tPS2TGroup* group, float x, float y)
{
    int column = clampCell(static_cast<int>(Resolver.RefMan.Table->INodeWide * (x + Resolver.RefMan.Table->TGroupSize * 0.5f) /
                                            Resolver.RefMan.Table->TGroupSize),
                           0, Resolver.RefMan.Table->INodeWide - 1);
    int row = clampCell(static_cast<int>(Resolver.RefMan.Table->INodeWide * (y + Resolver.RefMan.Table->TGroupSize * 0.5f) /
                                         Resolver.RefMan.Table->TGroupSize),
                        0, Resolver.RefMan.Table->INodeWide - 1);
    return &group->Nodes[row * Resolver.RefMan.Table->INodeWide + column];
}
#endif

INCLUDE_ASM("world/coursedata", findNamedScript__FP11cCourseDataPCc);
#ifdef SKIP_ASM
int findNamedScript(cCourseData* course, const char* name)
{
    if (course->Scripts) {
        for (int i = 0; i < course->Scripts->NumNamedScripts; i++) {
            if (stricmp_(name, course->Scripts->NamedScripts[i].Name) == 0) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("world/coursedata", getNamedScript__FP11cCourseDatai);
#ifdef SKIP_ASM
tScriptData* getNamedScript(cCourseData* course, int script)
{
    if (course->Scripts && script >= 0) {
        return &course->Scripts->NamedScripts[script].Script;
    }
    return 0;
}
#endif

INCLUDE_ASM("world/coursedata", _GLOBAL_$D$__15cPatchGroupList);

INCLUDE_ASM("world/coursedata", _GLOBAL_$I$__15cPatchGroupList);

INCLUDE_ASM("world/coursedata", clearGroups__11cCourseData);

INCLUDE_ASM("world/coursedata", addGroup__11cCourseDataP10tPS2TGroup);
#ifdef SKIP_ASM
// Inline, and defined after their callers: the compiler writes them behind the static initialiser, the last one first.
inline void cCourseData::addGroup(tPS2TGroup* group)
{
    GroupsInView.addGroup(group);
}

inline void cCourseData::clearGroups()
{
    GroupsInView.clear();
}
#endif

INCLUDE_ASM("world/coursedata", _$_15tSphereTreeList);

INCLUDE_ASM("world/coursedata", _$_15cPatchGroupList);

// Type info of cCourseResolve and SphereTreeBufCache, destructors, and copies of operator delete[] and operator delete.
INCLUDE_ASM("world/coursedata", func_00260FE0);

INCLUDE_ASM("world/coursedata", func_00261030);

INCLUDE_ASM("world/coursedata", func_00261038);

INCLUDE_ASM("world/coursedata", func_00261060);

INCLUDE_ASM("world/coursedata", func_002610A0__FPv);

INCLUDE_ASM("world/coursedata", func_002610E0__FPv);

// The unit's .data, at the end of the file (doc/data_sections.md).
#ifdef SKIP_ASM
cCourseData gCourseData;
#endif

tSpecularMap kSpecularMaps[24] = {
    { "garis", GM_TEXTYPE_DYNAMIC },
    { "garie", GM_TEXTYPE_DYNAMIC },
    { "snows", GM_TEXTYPE_DYNAMIC },
    { "snowe", GM_TEXTYPE_DYNAMIC },
    { "elyss", GM_TEXTYPE_DYNAMIC },
    { "elyse", GM_TEXTYPE_DYNAMIC },
    { "mesas", GM_TEXTYPE_DYNAMIC },
    { "mesae", GM_TEXTYPE_DYNAMIC },
    { "merqs", GM_TEXTYPE_DYNAMIC },
    { "merqe", GM_TEXTYPE_DYNAMIC },
    { "alohs", GM_TEXTYPE_DYNAMIC },
    { "alohe", GM_TEXTYPE_DYNAMIC },
    { "pipes", GM_TEXTYPE_DYNAMIC },
    { "pipee", GM_TEXTYPE_DYNAMIC },
    { "untrs", GM_TEXTYPE_DYNAMIC },
    { "untre", GM_TEXTYPE_DYNAMIC },
    { "tokys", GM_TEXTYPE_DYNAMIC },
    { "tokye", GM_TEXTYPE_DYNAMIC },
    { "trics", GM_TEXTYPE_DYNAMIC },
    { "trice", GM_TEXTYPE_DYNAMIC },
    { "alass", GM_TEXTYPE_DYNAMIC },
    { "alase", GM_TEXTYPE_DYNAMIC },
    { "fends", GM_TEXTYPE_DYNAMIC },
    { "fende", GM_TEXTYPE_DYNAMIC },
};
