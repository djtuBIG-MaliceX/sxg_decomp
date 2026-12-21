// sub_36021 @ 0x36021 size 0x36
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_36021(int a1)
{
  int v1; // eax
  __int16 result; // ax

  if ( *(_BYTE *)(a1 + 3) != 1 && *(_BYTE *)(a1 + 9) == 4 )
  {
    v1 = *(_DWORD *)(a1 + 44);
    LOBYTE(v1) = *(_BYTE *)(v1 + 49);
    sub_35F12(v1, a1, *(_BYTE *)(*(_DWORD *)(a1 + 36) + 28));
    result = *(_WORD *)(a1 + 72);
    if ( result < *(__int16 *)(a1 + 70) )
      *(_WORD *)(a1 + 74) = -*(_WORD *)(a1 + 74);
  }
  return result;
}

