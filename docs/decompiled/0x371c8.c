// sub_371C8 @ 0x371c8 size 0x6f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_371C8@<al>(int a1@<eax>, int a2)
{
  int v2; // ecx
  __int16 v3; // bx
  char v4; // dl
  unsigned __int8 v5; // al
  __int16 v6; // ax
  __int16 v7; // bx

  v2 = *(_DWORD *)(a1 + 36);
  v3 = 0;
  if ( *(_BYTE *)(a1 + 3) == 0 )
  {
    v4 = *(_BYTE *)(v2 + 81);
    if ( v4 != 0 )
    {
      v5 = *(_BYTE *)(a1 + 4) - 36;
      if ( v5 <= 0x3Du )
      {
        v6 = *(unsigned __int8 *)((char)v5 + v2 + 112);
        if ( v6 != 0 )
          v3 = (__int16)(v6 * v4) / 1024;
      }
    }
  }
  v7 = (unsigned __int8)sub_3444E(v2) + v3;
  if ( v7 > 15 )
    v7 = 15;
  if ( v7 < *(unsigned __int8 *)(a2 + 12) )
    LOBYTE(v7) = *(_BYTE *)(a2 + 12);
  return v7;
}

