# Declarations that differ from the definition (from the PC port, pin 7ef57978, 2026-12-24)
Do after the renames of the _Unknown units (paths below are the old ones). GCC links them, the Microsoft ABI does not. One declaration in the owner's header, 0 lost.
1. bxStringHash: defined u32 (bx/core/hashname.cpp), declared int in fe/fe3danim.cpp, fe/fe3dscene.cpp, fe/fe3dstates_title.h, object/railmannode.cpp, sound/bxaudio.cpp, _Unknown/tu_00157DA0.cpp, tu_001731F8.cpp.
2. createLensFX(int, int): defined cLensFXObjNode*, declared void in fe/fe3dscene.cpp and void* in main/game.cpp.
3. narrowTextPart(char*, const unsigned short*, int): defined char*, declared void in render/font.cpp.
4. bxSphereTree is a class (intersect/bxtree.h, objunknown346488.h), forward-declared struct in intersect/worldinttypes.h and _Unknown/tu_00257DC0.h.
5. Look also at: free operator-(t3Vector) in tu_001722E8 and tu_001C7E90, operator*(t3Matrix, t3Vector) in tu_00202520: class operators instead, if nothing is lost.
Then search the whole tree for more of the same kind (free declarations in .cpp files against their definition).
