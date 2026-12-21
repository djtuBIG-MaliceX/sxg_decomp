// sub_3C2CC @ 0x3c2cc size 0x6d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3C2CC(int a1, unsigned __int8 a2)
{
  __int16 v2; // cx
  __int16 v3; // ax
  __int16 v4; // ax

  v2 = *(unsigned __int8 *)(*(_DWORD *)(a1 + 36) + 28) - 64;
  if ( v2 > 0 )
  {
    v3 = (unsigned __int8)byte_511E0[(__int16)(*(unsigned __int8 *)(a1 + 109) + v2)];
    if ( (unsigned __int8)v3 >= a2 )
      v3 = a2;
  }
  else
  {
    v3 = a2;
    if ( a2 <= 0x37u )
    {
      v3 = a2 - (v2 >> 1);
      if ( v3 > 55 )
        v3 = 55;
    }
  }
  v4 = *(char *)(a1 + 106) + v3;
  if ( v4 <= 0 )
    v4 = 1;
  if ( v4 > 63 )
    LOBYTE(v4) = 63;
  return 2 * v4;
}

