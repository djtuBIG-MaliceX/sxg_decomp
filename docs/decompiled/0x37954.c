// sub_37954 @ 0x37954 size 0xae
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_37954(int a1)
{
  int v1; // edx
  __int16 v2; // ax
  int v3; // esi
  __int16 v4; // cx
  int v5; // ecx

  v1 = a1;
  v2 = *(char *)(a1 + 37);
  v3 = 0;
  if ( v2 != 64 )
  {
    v4 = *(_WORD *)(a1 + 110);
    if ( v4 != 0x2000 )
    {
      v5 = (v4 - 0x2000) >> 6;
      if ( (v5 & 0x8000u) == 0 )
      {
        LOWORD(v3) = sub_37754(v2, (unsigned __int16)v5);
      }
      else
      {
        LOWORD(v3) = sub_37754(v2, -(__int16)v5);
        v3 = -v3;
      }
    }
  }
  if ( *(_BYTE *)(v1 + 107) != 0 )
    LOWORD(v3) = sub_37754(*(char *)(v1 + 31), *(unsigned __int8 *)(v1 + 107)) + v3;
  if ( *(_BYTE *)(v1 + 109) != 0 )
    LOWORD(v3) = sub_37754(*(char *)(v1 + 72), *(unsigned __int8 *)(v1 + 109)) + v3;
  if ( *(_BYTE *)(v1 + 194) != 0 )
    LOWORD(v3) = sub_37754(*(char *)(v1 + 85), *(unsigned __int8 *)(v1 + 194)) + v3;
  if ( *(_BYTE *)(v1 + 195) != 0 )
    LOWORD(v3) = sub_37754(*(char *)(v1 + 92), *(unsigned __int8 *)(v1 + 195)) + v3;
  return v3;
}

