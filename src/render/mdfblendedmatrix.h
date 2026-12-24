#ifndef RENDER_MDFBLENDEDMATRIX_H
#define RENDER_MDFBLENDEDMATRIX_H

// One bone weight of a blended matrix.
struct tMdfBlendedMatrixComponent {
    /* 0x0 */ short m_iWeight; // in hundredths
    /* 0x2 */ unsigned char m_iMatrixId;
    /* 0x3 */ unsigned char m_iPartId;
};

// A matrix blended from several bone matrices.
struct tMdfBlendedMatrix {
    /* 0x0 */ int m_iNumMatrices;
    /* 0x4 */ tMdfBlendedMatrixComponent* m_matrixList;
    /* 0x8 */ int m_iMatrixId;
};

#endif /* RENDER_MDFBLENDEDMATRIX_H */
