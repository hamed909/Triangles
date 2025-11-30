// randomFloat.h
#ifndef RANDOMFLOAT_H
#define RANDOMFLOAT_H

#include <cstdlib>
#include <ctime>

inline float randomFloat()
{
    static bool seeded = false;
    if (!seeded)
    {
        srand(static_cast<unsigned int>(time(0)));
        seeded = true;
    }

    return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

#endif
