// sub_3459E @ 0x3459e size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3459E(int a1)
{
  int v1; // ecx
  int result; // eax

  v1 = *(__int16 *)(a1 + 110) - 0x2000;
  if ( v1 >= 8190 )
    v1 = 0x2000;
  result = (v1 * (__int16)(800 * (*(char *)(a1 + 35) - 64))) >> 16;
  *(_WORD *)(a1 + 280) = result;
  return result;
}

