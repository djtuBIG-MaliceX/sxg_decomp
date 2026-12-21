// sub_3736A @ 0x3736a size 0xde
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3736A(int a1)
{
  int v1; // edi
  int v2; // eax

  v1 = 0;
  if ( *(_BYTE *)(a1 + 39) != 0 )
  {
    v2 = (*(__int16 *)(a1 + 110) - 0x2000) / 256;
    if ( (_WORD)v2 != 0 )
    {
      if ( (v2 & 0x8000u) != 0 )
        v2 = (*(__int16 *)(a1 + 110) - 0x2000) / -256;
      v1 = (__int16)(*(char *)(a1 + 39) * (_WORD)v2) / 256;
    }
  }
  if ( *(_BYTE *)(a1 + 33) != 0 && *(_BYTE *)(a1 + 107) != 0 )
    v1 += *(char *)(a1 + 33) * *(unsigned __int8 *)(a1 + 107) / 1024;
  if ( *(_BYTE *)(a1 + 74) != 0 && *(_BYTE *)(a1 + 109) != 0 )
    v1 += *(char *)(a1 + 74) * *(unsigned __int8 *)(a1 + 109) / 1024;
  if ( *(_BYTE *)(a1 + 87) != 0 && *(_BYTE *)(a1 + 194) != 0 )
    v1 += *(char *)(a1 + 87) * *(unsigned __int8 *)(a1 + 194) / 1024;
  if ( *(_BYTE *)(a1 + 94) != 0 && *(_BYTE *)(a1 + 195) != 0 )
    LOWORD(v1) = *(char *)(a1 + 94) * *(unsigned __int8 *)(a1 + 195) / 1024 + v1;
  return v1;
}

