# func_0012C4D0 (_Unknown/tu_0012C0E8), w02, round 3

Matches (100%) only with one calculation, 1 - place^4, split over statements. On the branch: 97.9% partial.

Matching form (was commit f70b0887 on w02-r3, reverted):

    float edge = place * place;
    float sine, cosine;
    func_00250C10(place * spread, &sine, &cosine);
    edge *= edge;
    float taper = 1.0f - edge;

Kept form (97.9%):

    float square = place * place;
    float sine, cosine;
    func_00250C10(place * spread, &sine, &cosine);
    float taper = 1.0f - square * square;

SSX 3 source: this function was not found there. Its spray code does square in a step of its own elsewhere
(src/visualfx/dynamicsprayfx.cpp: `ramp *= ramp;` in updateCloudySpray, `scale *= scale;` for the landing spray),
so the idiom is EA-plausible, but that is not a source for this function.
