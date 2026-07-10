; cpuid.asm — C-callable wrapper around the CPUID instruction.
; Target: x86-64, System V AMD64 ABI (Linux / macOS).
; Assemble with: nasm -f elf64 cpuid.asm -o cpuid.o
;
; C prototype (see cpuid.h):
;   void cpuid_query(unsigned int leaf, unsigned int subleaf, unsigned int out[4]);
;
; out[0] = EAX, out[1] = EBX, out[2] = ECX, out[3] = EDX after CPUID executes
; with EAX=leaf, ECX=subleaf on entry.

BITS 64

section .text
global cpuid_query

; SysV calling convention: leaf -> edi, subleaf -> esi, out -> rdx
cpuid_query:
    push    rbx                 ; rbx is callee-saved and CPUID clobbers it

    mov     r8, rdx             ; save 'out' pointer: CPUID clobbers edx itself
    mov     eax, edi            ; leaf
    mov     ecx, esi            ; subleaf
    cpuid                       ; eax/ebx/ecx/edx now hold the result

    mov     [r8],    eax
    mov     [r8+4],  ebx
    mov     [r8+8],  ecx
    mov     [r8+12], edx

    pop     rbx
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
