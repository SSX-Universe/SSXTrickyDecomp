# cFE3DStateUserName::func_00274DF0 (fe/fe3dstates_title) with an unused local

From w05. Not on main: the body there is 92.5% without the local. This version matches:

    void cFE3DStateUserName::func_00274DF0(cFE3DState* other)
    {
        cFE3D* scene = D_00337C58->Unknown734;
        sprintf(Unknown54, reinterpret_cast<const char*>(D_0032B390.func_00164918(*D_0032B390.func_00164318(Unknown2E))));

The rest stays as it is on main; `scene` is never read.

For: retail loads %hi(D_00337C58) into s2 at the top and first uses it after four calls. An address that is computed once
at the top fits a read of D_00337C58 there whose result was thrown away. Other pages of the unit start with this same line.

Against: an unused local. Nothing in the code uses the scene, so a discarded inline getter would fit as well.

It becomes a yes with an inline function that reads D_00337C58 and is called at the top of this function.
