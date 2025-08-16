;--------------
;   void sort_asm(int* arr, int size) { 
;       for(int i = 1; i < size; i++) {
;           int key = arr[i]
;           int j = i - 1;
;           while(j >= 0 && arr[j] > key) {
;               arr[j + 1] = arr[j];
;               j = j - 1;
;           }
;           
;           arr[j + 1] = key;
;       }
;   }
;--------------

section .text
global _sort_asm 

; void sort_asm(int* arr, int size)
_sort_asm:
    push    ebp
    mov     ebp, esp

    push    ebx
    push    esi
    push    edi

    mov     esi, [ebp+8]       ; esi = arr
    mov     ecx, [ebp+12]      ; ecx = size

    cmp     ecx, 2
    jl      .exit

    mov     eax, 1             ; i = 1

.outer_loop:
    cmp     eax, ecx
    jge     .exit

    mov     edx, [esi + eax*4] ; key
    mov     edi, eax

.inner_loop:
    cmp     edi, 0
    je      .insert_key

    mov     ebx, [esi + (edi-1)*4]
    cmp     ebx, edx
    jle     .insert_key

    mov     [esi + edi*4], ebx
    dec     edi
    jmp     .inner_loop

.insert_key:
    mov     [esi + edi*4], edx
    inc     eax
    jmp     .outer_loop

.exit:
    pop     edi
    pop     esi
    pop     ebx
    pop     ebp
    ret
