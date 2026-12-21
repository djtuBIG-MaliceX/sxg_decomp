// sub_36057 @ 0x36057 size 0x6c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_36057@<al>(int a1@<eax>)
{
  unsigned __int8 v2; // al
  int v3; // eax
  _BYTE *v4; // edi
  int v5; // eax
  __int16 v6; // ax
  unsigned __int8 v7; // cl

  *(_WORD *)(a1 + 70) = *(_WORD *)(a1 + 72);
  v2 = *(_BYTE *)(a1 + 9) + 1;
  *(_BYTE *)(a1 + 9) = v2;
  v3 = v2 - 1;
  v4 = *(_BYTE **)(a1 + 44);
  *(_BYTE *)(a1 + 81) = -63;
  if ( v3 != 0 )
  {
    v5 = v3 - 1;
    if ( v5 != 0 )
      return v5;
  }
  else
  {
    v6 = (unsigned __int8)v4[51];
    if ( (_BYTE)v6 != v4[52] )
    {
      LOBYTE(v6) = v4[47];
      sub_35F12(v6, a1, 0x40u);
      v7 = v4[52];
      goto LABEL_9;
    }
    *(_BYTE *)(a1 + 9) = 2;
  }
  LOBYTE(v5) = v4[52];
  if ( (_BYTE)v5 == v4[53] )
  {
    *(_BYTE *)(a1 + 9) = 3;
    return v5;
  }
  sub_35F12((unsigned __int8)v4[48], a1, *(_BYTE *)(*(_DWORD *)(a1 + 36) + 27));
  v7 = v4[53];
LABEL_9:
  LOBYTE(v5) = sub_35FE9(a1, v7);
  return v5;
}

