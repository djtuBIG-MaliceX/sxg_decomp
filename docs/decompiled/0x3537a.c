// sub_3537A @ 0x3537a size 0x7d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_3537A@<al>(int a1@<edi>, int a2@<esi>, int a3)
{
  __int16 v3; // bx
  char v4; // al
  char result; // al

  *(_BYTE *)(a2 + 119) = **(_BYTE **)(a1 + 36);
  v3 = (__int16)(sub_3AFED(*(_DWORD *)(*(_DWORD *)(a2 + 36) + 232)) * *(unsigned __int8 *)(a3 + 55)) / 99;
  if ( v3 != 0 )
  {
    sub_3C147(a3, a1);
    v3 += *(char *)(a1 + 8);
    if ( v3 < 0 )
      v3 = 0;
  }
  if ( v3 > 128 )
    LOBYTE(v3) = 0x80;
  *(_BYTE *)(a2 + 117) = v3;
  v4 = sub_3BF84(a2, a3, a1);
  *(_BYTE *)(a2 + 113) = 0;
  *(_BYTE *)(a2 + 118) = v4;
  byte_F45C0 = sub_377B6(a2);
  result = (unsigned __int8)byte_F45C0 >> 1;
  *(_BYTE *)(a2 + 116) = (unsigned __int8)byte_F45C0 >> 1;
  return result;
}

