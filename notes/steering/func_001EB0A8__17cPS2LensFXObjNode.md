# func_001EB0A8__17cPS2LensFXObjNodeP8tLensSun (0x001EB0A8, _Unknown/tu_001EA408, w11)

45.53% in the source, 52.27% with an empty `do {} while (0)` after the header of the rays. Not a full match either way.
What it changes: GCC doesn't move instructions across it. Retail finishes all stores before that place first and loads after it.
Evidence: both functions of the class show it at one place each. A debug macro compiled out of the release build would leave exactly this; that
there was one is a guess. Inline functions, a wider alias type and other orders don't do it. The helpers (packUV, packXYZ, packRGBAQ) are in the source.

```cpp
void cPS2LensFXObjNode::func_001EB0A8(tLensSun* sun)
{
    if (sun->Active) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        int x0, y0, x1, y1;
        int red, green, blue, alpha;
        int offsetX, offsetY, z, numRays, centreX, centreY;
        float level;
        unsigned long* packet;
        offsetX = 0x800 - graphics->FrameWidth / 2;
        offsetY = 0x800 - graphics->FrameHeight / 2;
        z = static_cast<int>(sun->Unknown20);
        x0 = (offsetX + sun->Quad.X) << 4;
        y0 = (offsetY + sun->Quad.Y) << 4;
        x1 = (offsetX + (sun->Quad.X + sun->Quad.W)) << 4;
        y1 = (offsetY + (sun->Quad.Y + sun->Quad.H)) << 4;
        red = static_cast<int>(sun->Red * 128.0f);
        green = static_cast<int>(sun->Green * 128.0f);
        blue = static_cast<int>(sun->Blue * 128.0f);
        alpha = static_cast<int>(sun->Visibility * Unknown2FC4[3] * 128.0f);
        packet = &Packet[PacketSize];
        PacketSize += 12;
        packet[0] = 0x10000005;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = 0x5000000400000000;
        packet[4] = 0x6400000000008001;
        packet[5] = 0x535310;
        packet[6] = 0x156;
        packet[7] = packRGBAQ(red, green, blue, alpha, 1.0f);
        packet[8] = packUV(sun->Quad.U << 4, sun->Quad.V << 4);
        packet[9] = packXYZ(x0, y0, z);
        packet[10] = packUV(((sun->Quad.U + sun->Quad.UW) << 4) - 16, ((sun->Quad.V + sun->Quad.VH) << 4) - 16);
        packet[11] = packXYZ(x1, y1, z);
        numRays = sun->NumPoints - 1;
        packet = &Packet[PacketSize];
        packet[0] = (numRays * 3 + 4) | 0x10000000;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = static_cast<unsigned long>((numRays * 3 + 3) | 0x50000000) << 32;
        packet[4] = 0x1400000000008001;
        packet[5] = 0;
        packet[6] = 0x14B;
        packet[7] = 0;
        packet[8] = (numRays | 0x8000) | 0x6400000000000000;
        packet[9] = 0x515151;
        PacketSize += 10;
        do {} while (0);
        level = sun->Visibility * Unknown2FC4[4] * 128.0f;
        centreX = (offsetX + static_cast<int>(sun->Centre.X)) << 4;
        centreY = (offsetY + static_cast<int>(sun->Centre.Y)) << 4;
        red = static_cast<int>(sun->RayRed * 128.0f);
        green = static_cast<int>(sun->RayGreen * 128.0f);
        blue = static_cast<int>(sun->RayBlue * 128.0f);
        for (int i = 0; i < sun->NumPoints - 1; i++) {
            x0 = (offsetX + static_cast<int>((sun->Points + i)->X)) << 4;
            y0 = (offsetY + static_cast<int>((sun->Points + i)->Y)) << 4;
            x1 = (offsetX + static_cast<int>((sun->Points + i + 1)->X)) << 4;
            y1 = (offsetY + static_cast<int>((sun->Points + i + 1)->Y)) << 4;
            alpha = static_cast<int>(level * sun->Alphas[i].Centre);
            packet = &Packet[PacketSize];
            packet[0] = packRGBAQ(red, green, blue, alpha, 1.0f);
            packet[1] = packXYZ(centreX, centreY, z);
            packet[2] = packRGBAQ(red, green, blue, static_cast<int>(level * sun->Alphas[i].Edge * sun->Alphas[i].Centre), 1.0f);
            packet[3] = packXYZ(x0, y0, z);
            packet[4] = packRGBAQ(red, green, blue, static_cast<int>(level * sun->Alphas[i + 1].Edge * sun->Alphas[i].Centre), 1.0f);
            packet[5] = packXYZ(x1, y1, z);
            PacketSize += 6;
        }
    }
}
```
