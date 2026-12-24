# cBxCamera::func_00173C18 (_Unknown/tu_001731F8), w04

71.7% in the source. MATCH with a local pointer to the shared view:

    cBxCamera* shared = &D_003368B0;
    if (D_00337774 && this != shared) {
        return shared->func_00173C18();
    }
    return &Unknown42C;
