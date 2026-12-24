# func_001EAB90__17cPS2LensFXObjNodeP9tLensHalo (0x001EAB90, _Unknown/tu_001EA408, w11)

33.10% in the source, 40.92% with an empty `do {} while (0)` before the third rectangle. Not a full match either way.
What it changes: GCC doesn't move instructions across it. Retail finishes all stores before that place first and loads after it.
Evidence: both functions of the class show it at one place each. A debug macro compiled out of the release build would leave exactly this; that
there was one is a guess. Inline functions, a wider alias type and other orders don't do it. The helpers (packUV, packXYZ, packRGBAQ) are in the source.

```cpp
void cPS2LensFXObjNode::func_001EAB90(tLensHalo* halo)
{
    if (halo->Active) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        int x0, y0, x1, y1, x2, y2, x3, y3, u0, v0, u1, v1, alpha;
        int offsetX = 0x800 - graphics->FrameWidth / 2;
        int offsetY = 0x800 - graphics->FrameHeight / 2;
        float level = halo->Unknown48 * halo->Visibility;
        int red = static_cast<int>(halo->Red * 128.0f);
        int green = static_cast<int>(halo->Green * 128.0f);
        int blue = static_cast<int>(halo->Blue * 128.0f);
        int z = static_cast<int>(halo->Unknown20);
        unsigned long* packet = &Packet[PacketSize];
        alpha = static_cast<int>(level * Unknown2FC4[0] * 128.0f);
        x0 = (offsetX + halo->Quads[0].X) << 4;
        y0 = (offsetY + halo->Quads[0].Y) << 4;
        x1 = (offsetX + (halo->Quads[0].X + halo->Quads[0].W)) << 4;
        y1 = (offsetY + (halo->Quads[0].Y + halo->Quads[0].H)) << 4;
        u0 = halo->Quads[0].U << 4;
        v0 = halo->Quads[0].V << 4;
        u1 = ((halo->Quads[0].U + halo->Quads[0].UW) << 4) - 16;
        v1 = ((halo->Quads[0].V + halo->Quads[0].VH) << 4) - 16;
        packet[0] = 0x1000000F;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = 0x5000000E00000000;
        packet[4] = 0x6400000000008001;
        packet[5] = 0x535310;
        packet[6] = 0x156;
        packet[7] = packRGBAQ(red, green, blue, alpha, 1.0f);
        packet[8] = packUV(u0, v0);
        packet[9] = packXYZ(x0, y0, z);
        packet[10] = packUV(u1, v1);
        packet[11] = packXYZ(x1, y1, z);
        alpha = static_cast<int>(level * Unknown2FC4[1] * 128.0f);
        x0 = (offsetX + halo->Quads[1].X) << 4;
        y0 = (offsetY + halo->Quads[1].Y) << 4;
        x1 = (offsetX + (halo->Quads[1].X + halo->Quads[1].W)) << 4;
        y1 = (offsetY + (halo->Quads[1].Y + halo->Quads[1].H)) << 4;
        u0 = halo->Quads[1].U << 4;
        v0 = halo->Quads[1].V << 4;
        u1 = ((halo->Quads[1].U + halo->Quads[1].UW) << 4) - 16;
        v1 = ((halo->Quads[1].V + halo->Quads[1].VH) << 4) - 16;
        packet[12] = 0x6400000000008001;
        packet[13] = 0x535310;
        packet[14] = 0x156;
        packet[15] = packRGBAQ(red, green, blue, alpha, 1.0f);
        packet[16] = packUV(u0, v0);
        packet[17] = packXYZ(x0, y0, z);
        packet[18] = packUV(u1, v1);
        packet[19] = packXYZ(x1, y1, z);
        do {} while (0);
        alpha = static_cast<int>(level * Unknown2FC4[2] * 128.0f);
        u0 = halo->U << 4;
        v0 = halo->V << 4;
        u1 = ((halo->U + halo->UW) << 4) - 16;
        v1 = ((halo->V + halo->VH) << 4) - 16;
        x0 = (offsetX + static_cast<int>(halo->Corners[0].X)) << 4;
        y0 = (offsetY + static_cast<int>(halo->Corners[0].Y)) << 4;
        x1 = (offsetX + static_cast<int>(halo->Corners[1].X)) << 4;
        y1 = (offsetY + static_cast<int>(halo->Corners[1].Y)) << 4;
        x2 = (offsetX + static_cast<int>(halo->Corners[3].X)) << 4;
        y2 = (offsetY + static_cast<int>(halo->Corners[3].Y)) << 4;
        x3 = (offsetX + static_cast<int>(halo->Corners[2].X)) << 4;
        y3 = (offsetY + static_cast<int>(halo->Corners[2].Y)) << 4;
        packet[20] = 0xA400000000008001;
        packet[21] = 0x5353535310;
        packet[22] = 0x154;
        packet[23] = packRGBAQ(red, green, blue, alpha, 1.0f);
        packet[24] = packUV(u0, v0);
        packet[25] = packXYZ(x0, y0, 1);
        packet[26] = packUV(u1, v0);
        packet[27] = packXYZ(x1, y1, 1);
        packet[28] = packUV(u0, v1);
        packet[29] = packXYZ(x2, y2, 1);
        packet[30] = packUV(u1, v1);
        packet[31] = packXYZ(x3, y3, 1);
        PacketSize += 32;
    }
}
```
