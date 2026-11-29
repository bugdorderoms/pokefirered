#include "global.h"
#include "random.h"

u32 gRngValue;

void SeedRng(u16 seed)
{
    gRngValue = seed;
}

u16 Random(void)
{
    gRngValue = ISO_RANDOMIZE(gRngValue);
    return gRngValue >> 16;
}

#define SHUFFLE_IMPL \
    u32 tmp; \
    --n; \
    while (n > 1) \
    { \
        int j = (Random() * (n + 1)) >> 16; \
        SWAP(data[n], data[j], tmp); \
        --n; \
    }

void Shuffle8(void *data_, size_t n)
{
    u8 *data = data_;
    SHUFFLE_IMPL;
}

void Shuffle16(void *data_, size_t n)
{
    u16 *data = data_;
    SHUFFLE_IMPL;
}

void Shuffle32(void *data_, size_t n)
{
    u32 *data = data_;
    SHUFFLE_IMPL;
}

void ShuffleN(void *data, size_t n, size_t size)
{
    void *tmp = alloca(size);
    
    --n;
    
    while (n > 1)
    {
        int j = (Random() * (n + 1)) >> 16;
        
        memcpy(tmp, (u8 *)data + n * size, size); // tmp = data[n];
        memcpy((u8 *)data + n * size, (u8 *)data + j * size, size); // data[n] = data[j];
        memcpy((u8 *)data + j * size, tmp, size); // data[j] = tmp;
        
        --n;
    }
}

__attribute__((weak, alias("RandomUniformDefault")))
u32 RandomUniform(u32 randomTag, u32 lo, u32 hi);

__attribute__((weak, alias("RandomUniformExceptDefault")))
u32 RandomUniformExcept(u32 randomTag, u32 lo, u32 hi, bool32 (*reject)(u32));

__attribute__((weak, alias("RandomWeightedArrayDefault")))
u32 RandomWeightedArray(u32 randomTag, u32 sum, u32 n, const u8 *weights);

__attribute__((weak, alias("RandomElementArrayDefault")))
const void *RandomElementArray(u32 randomTag, const void *array, u32 size, u32 count);

u32 RandomUniformDefault(u32 randomTag, u32 lo, u32 hi)
{
    return lo + (((hi - lo + 1) * Random()) >> 16);
}

u32 RandomUniformExceptDefault(u32 randomTag, u32 lo, u32 hi, bool32 (*reject)(u32))
{
    while (TRUE)
    {
        u32 n = lo + (((hi - lo + 1) * Random()) >> 16);
        
        if (!reject(n))
            return n;
    }
}

u32 RandomWeightedArrayDefault(u32 randomTag, u32 sum, u32 n, const u8 *weights)
{
    s32 i, targetSum = (sum * Random()) >> 16;

    for (i = 0; i < n - 1; i++)
    {
        targetSum -= weights[i];
        if (targetSum < 0)
            return i;
    }
    return n - 1;
}

const void *RandomElementArrayDefault(u32 randomTag, const void *array, u32 size, u32 count)
{
    return (const u8 *)array + size * RandomUniformDefault(randomTag, 0, count - 1);
}
