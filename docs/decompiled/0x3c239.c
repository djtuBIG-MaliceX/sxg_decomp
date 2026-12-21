// sub_3C239 @ 0x3c239 size 0x39
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_3C239@<al>(char a1@<al>, int a2@<esi>)
{
  __int16 v2; // cx
  char v3; // al

  v2 = *(unsigned __int8 *)(*(_DWORD *)(a2 + 36) + 26) - 64;
  if ( v2 > 0 && a1 > (char)(((__int16)(63 - v2) >> 2) + 2) )
    a1 = ((__int16)(63 - v2) >> 2) + 2;
  v3 = *(_BYTE *)(a2 + 106) + a1;
  if ( v3 > 0 )
  {
    if ( v3 > 63 )
      v3 = 63;
  }
  else
  {
    v3 = 1;
  }
  return 2 * v3;
}

