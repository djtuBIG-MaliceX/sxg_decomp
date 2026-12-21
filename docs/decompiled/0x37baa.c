// sub_37BAA @ 0x37baa size 0x48
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_37BAA(int a1)
{
  bool v1; // zf
  __int16 v2; // ax
  __int16 result; // ax

  v1 = *(_WORD *)(a1 + 16) == 0;
  *(_BYTE *)(a1 + 113) = 0;
  if ( v1 )
  {
    result = sub_37B96(a1);
    v1 = *(_BYTE *)(a1 + 2) == 0;
    *(_BYTE *)(a1 + 136) = 0;
    *(_WORD *)(a1 + 22) = 0;
    *(_WORD *)(a1 + 24) = 0;
    if ( !v1 )
      *(_BYTE *)(a1 + 2) = 1;
    *(_BYTE *)(a1 + 107) = 62;
  }
  else
  {
    v2 = *(_WORD *)a1;
    *(_WORD *)(a1 + 16) = 0;
    return sub_32D43(v2);
  }
  return result;
}

