// TODO: The following code uses rand() which is not suitable for cryptographic purposes.
// also, the random number generation can be improved. See here for reference: https://en.cppreference.com/w/cpp/numeric/random/rand.html
// or consider using C++17 <random> library for better randomness.

/// <summary>
/// Generates a pseudo-random (null-terminated) alphanumeric string of specified length using a lookup table
/// Note: the output buffer must already be allocated
/// </summary>
void gen_random(char *s, const int len)
{
    static const char alphanum[] =
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz";

    for (int i = 0; i < len; ++i)
    {
        s[i] = alphanum[rand() % (sizeof(alphanum) - 1)];
    }
    s[len] = 0;
}
