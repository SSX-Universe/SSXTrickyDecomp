# func_0025F598__FP17cObjUnknown346488PCc (src/_Unknown/tu_0025EDF0.cpp)
Left at 99.9%. The version with the local `packed` in the first loop matches, but the local only steers. It is in commit eb262f46:
```cpp
INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025F598__FP17cObjUnknown346488PCc);
#ifdef SKIP_ASM
// Loads the course's script file: the instances' and rails' flags, the scripts, the sphere trees and collision meshes.
void func_0025F598(cObjUnknown346488* obj, const char* name)
{
    MEM_fill(&D_003D2D70, 0, sizeof(tInstanceScripts));
    D_003D2D70.Unknown00 = 1000.0f;
    D_003D2D70.Unknown04 = 0.5f;
    D_003D2D70.Index = -1;
    D_003D2D70.Unknown12 = -1;
    D_003D2D70.Flags |= 1;
    D_003D2D70.Flags &= 0xFFFFFFFB;
    D_003D2D70.Flags |= 2;
    D_003D2D70.Flags <<= 16;
    D_003D2D70.SurfaceType = -1;

    int i;
    tInstanceRecord* inst;
    int numInstances = obj->Resolver.Header->Count;
    for (i = 0; i < numInstances; i++) {
        inst = reinterpret_cast<tInstanceRecord*>(obj->Resolver.func_00254A28(i));
        inst->UnknownEC = &D_003D2D70;
        inst->m_iFlags = D_003D2D70.Flags;
    }
    if (!FILE_exists(name)) {
        return;
    }
    obj->Scripts = static_cast<tCourseScripts*>(FILE_loadpack(name, 0));
    if (obj->Scripts->Version != 0x1500 || obj->Scripts->NumInstances != obj->Resolver.Header->Count) {
        delete[] reinterpret_cast<char*>(obj->Scripts);
        obj->Scripts = 0;
        return;
    }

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

    int* index = obj->Scripts->InstanceIndices;
    for (i = 0; i < numInstances; i++) {
        inst = reinterpret_cast<tInstanceRecord*>(obj->Resolver.func_00254A28(i));
        tInstanceScripts* scripts = &obj->Scripts->InstanceScripts[*index++];
        inst->UnknownEC = scripts;
        inst->m_iFlags = scripts->Flags;
        if ((inst->m_iFlags >> 16) & 0x2000) {
            inst->m_Model->Unknown10 |= 0x10;
        }
        if ((inst->m_iFlags >> 16) & 0x2000) {
            inst->m_Model->Unknown10 |= 0x10;
        }
    }

    int numRails = obj->Scripts->NumRails;
    for (i = 0; i < numRails; i++) {
        tRailResource* rail = reinterpret_cast<tRailResource*>(obj->Resolver.func_00254B20(i));
        tRailScript script = obj->Scripts->Rails[i];
        rail->Unknown24 = script.Unknown4;
        rail->Flags = (script.Flags & 0xFFFF0000) | (script.Flags >> 16);
    }

    int numLists = obj->Scripts->NumSphereTreeLists;
    if (numLists > 0) {
        obj->SphereTrees = new ("SphereTrees", 0) tSphereTreeList[numLists];
        SphereTreeBufCache cache;
        cache.initCache(10, 4, 2, 5);
        int id = 0;
        int count = 0;
        for (i = 0; i < obj->Scripts->NumSphereTreeLists; i++) {
            tPackedModels* packed = &obj->Scripts->SphereTreeLists[i];
            count += packed->Count; // 99.9% without the name for the entry
        }
        obj->AllSphereTrees = new ("SphereTrees", 0) bxSphereTree[count];
        int first = 0;
        for (i = 0; i < obj->Scripts->NumSphereTreeLists; i++) {
            tPackedModels* packed = &obj->Scripts->SphereTreeLists[i];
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

    int numModels = obj->Scripts->NumPolyModelLists;
    if (numModels > 0) {
        obj->PolyModelMeshes = new ("Poly Models", 0) tPolyModelMeshList[numModels];
        int k;
        int count = 0;
        for (k = 0; k < obj->Scripts->NumPolyModelLists; k++) {
            tPackedModels* packed = &obj->Scripts->PolyModelLists[k];
            count += packed->Count;
        }
        obj->AllPolyModelMeshes = new ("Poly Models", 0) tPolyModelMesh[count];
        int first = 0;
        for (k = 0; k < obj->Scripts->NumPolyModelLists; k++) {
            tPackedModels* packed = &obj->Scripts->PolyModelLists[k];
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
                int padding = head->Padding; // needed for the match, 98.6% when read below
                data += sizeof(tPackedMesh);
                mesh->NumFaces = numFaces;
                mesh->Unknown04 = numVertices;
                mesh->Face = reinterpret_cast<int(*)[3]>(data);
                // The cursor passes the faces and the padding separately: one step for both falls to 96.2%.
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
```
