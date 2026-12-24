# cBxCamera::func_00174238 (_Unknown/tu_001731F8), w04

97.5% in the source. MATCH with the divisor 1.0 as a local; retail does divide by 1.0 (the full version is in 25f191d3):

    float positionFrames = 1.0f;
    float frames = Unknown484.Unknown48;
    ...
        Unknown42C.Unknown00 += divided(target - Unknown42C.Unknown00, positionFrames);

On the branch since round 3: the coordinator allowed the local under item 111, because retail divides 1.0 by it at run time (0x001743E4).
