// sub_35E3E @ 0x35e3e size 0x6d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_35E3E(int a1, int a2)
{
  int v2; // edx
  __int16 v3; // cx
  unsigned __int8 v4; // cl
  __int16 v5; // ax
  __int16 v6; // ax

  v2 = a1;
  v3 = *(char *)(a2 + 77) - 64;
  if ( *(_BYTE *)(a2 + 77) == 64 )
  {
    v4 = 0;
  }
  else
  {
    if ( v3 <= 0 )
      v5 = -18 * v3 * *(unsigned __int8 *)(a1 + 120);
    else
      v5 = 18 * v3 * (128 - *(unsigned __int8 *)(a1 + 120));
    v4 = HIBYTE(v5);
  }
  v6 = *(unsigned __int8 *)(a2 + 31) - v4;
  if ( v6 < 0 )
    v6 = 0;
  if ( *(_BYTE *)(a1 + 3) == 2 )
    v6 = sub_35BCE(a1, 2 * v6);
  return sub_35C0A(v2, v6);
}

