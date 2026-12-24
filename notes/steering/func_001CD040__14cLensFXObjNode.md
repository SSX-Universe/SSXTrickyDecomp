# cLensFXObjNode::func_001CD040 (render/lightman), 99.78%
MATCHES (3128/3128, objdiff) with one unused local at the top: `t4Matrix unusedMatrix;` before
`float sinHeading, cosHeading, sinPitch, cosPitch;`. Retail's frame has 0x40 bytes that nothing touches.
Not committed: unused locals are out. Using it (a copy of the view matrix) costs four lq/sq pairs: 94%.
