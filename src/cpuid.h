#ifndef CPUID_QUERY_H
#define CPUID_QUERY_H

#ifdef __cplusplus
extern "C" {
#endif

/* Runs CPUID with EAX=leaf, ECX=subleaf and stores the result registers
 * into out[0..3] = { EAX, EBX, ECX, EDX }.
 * out must point to at least 4 unsigned ints.
 */
void cpuid_query(unsigned int leaf, unsigned int subleaf, unsigned int out[4]);

#ifdef __cplusplus
}
#endif

#endif /* CPUID_QUERY_H */
