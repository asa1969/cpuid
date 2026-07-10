#include <stdio.h>
#include <string.h>
#include "cpuid.h"

int main(void) {
    unsigned int r[4];

    /* Leaf 0: highest basic leaf in EAX, vendor string in EBX/EDX/ECX */
    cpuid_query(0, 0, r);
    char vendor[13];
    memcpy(vendor + 0, &r[1], 4);
    memcpy(vendor + 4, &r[3], 4);
    memcpy(vendor + 8, &r[2], 4);
    vendor[12] = '\0';
    printf("Highest basic leaf: %u\n", r[0]);
    printf("Vendor string:      %s\n", vendor);

    /* Leaf 1: feature bits */
    cpuid_query(1, 0, r);
    printf("Leaf 1 EAX (signature): 0x%08x\n", r[0]);
    printf("Leaf 1 EDX (features):  0x%08x\n", r[3]);
    printf("Leaf 1 ECX (features):  0x%08x\n", r[2]);

    return 0;
}
