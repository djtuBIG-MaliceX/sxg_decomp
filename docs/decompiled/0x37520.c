// sub_37520 @ 0x37520 size 0xcd
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_37520(int a1)
{
  int v1; // ebx
  int v2; // edx
  __int16 v3; // bp
  int v4; // edi

  v1 = 0;
  v2 = *(__int16 *)(a1 + 110) / 64 - 128;
  if ( *(__int16 *)(a1 + 110) / 64 != 128 )
  {
    if ( (v2 & 0x8000u) != 0 )
      v2 = 128 - *(__int16 *)(a1 + 110) / 64;
    v1 = (__int16)v2 * *(char *)(a1 + 38) / 128;
  }
  v3 = *(unsigned __int8 *)(a1 + 107);
  if ( *(_BYTE *)(a1 + 107) != 0 )
  {
    v4 = *(_DWORD *)(a1 + 232);
    if ( v4 != 0 && *(_BYTE *)(v4 + 2) == 0xFF )
      *(_BYTE *)(a1 + 32) = *(_BYTE *)(v4 + 89);
    v1 += v3 * *(char *)(a1 + 32) / 128;
  }
  if ( *(_BYTE *)(a1 + 109) != 0 )
    v1 += *(unsigned __int8 *)(a1 + 109) * *(char *)(a1 + 73) / 128;
  if ( *(_BYTE *)(a1 + 194) != 0 )
    v1 += *(unsigned __int8 *)(a1 + 194) * *(char *)(a1 + 86) / 128;
  if ( *(_BYTE *)(a1 + 195) != 0 )
    LOWORD(v1) = *(unsigned __int8 *)(a1 + 195) * *(char *)(a1 + 93) / 128 + v1;
  if ( (__int16)v1 > 127 )
    LOBYTE(v1) = 127;
  return v1;
}

