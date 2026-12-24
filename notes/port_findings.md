# What the PC port found by running the code (SSX Universe Manager, 2026-12-24, port commit 5e0b129)

Check each against retail before using it; tell which you took over.

1. The same records under two names (name them once, one struct in one header, if everything still matches):
   - tInstanceRecord (object/counternode.h) = cAIUnknownRefItem (ai/airefman.h)
   - tMeshQuadRecord, tMeshQuadContext (render/graphicsman.h) = tPS2Mesh, tPS2MeshContext (main/courseresolve_ps2.h)
   - tAnimRecord, tChannelRecord (object/keyframeanim.h) = tPS2Animation, tPS2Channel
   - tCameraAnimation (object/railmannode.h) = tPS2Camera; so Unknown50 is Length (frames, float), 0x54 AnimationOffset is Record
2. cAIUnknownRefHeader: Unknown54/Unknown18 = material blocks and count (indexMaterialBlocks), Unknown64/Unknown28 = texture flips and
   count, Unknown70 = particle model pointers (getParticleModel), Unknown78 = camera pointers (getCamera)
3. getParticleModel(&RefMan as cCourseData*) in main/courseresolve_common, getWScriptHeaderId(man as cCourseData*) in world/coursedata:
   works because Resolver is at 0 of cCourseData and RefMan at 0 of it (vtable at 0x10 with this compiler). Worth a comment.
4. MemPool_Alloc (bx/blockman) returns 0 when no group fits; operator new (realmem.h) passes it on; callers do not check.
5. tCameraNodeData::Name is used by cFE3DCameraScripted ("fecam_modeSelectIntroShape", bxStringHash, findCameraByHash).
6. cBXAudio::Unknown6E98/Unknown6E9C = the number of jukebox songs and their names (LoadJukeboxNames, [GLOBAL] of
   data/config/jukebox.inf, at most 22)
7. cMeshAnimFrame, cAnimFrameState write 0x48 bytes of themselves to replay frames (writeToReplayFrame)
