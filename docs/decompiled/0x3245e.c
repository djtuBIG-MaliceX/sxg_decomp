// sub_3245E @ 0x3245e size 0x8a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_3245E@<al>(int a1@<ecx>, int a2@<esi>)
{
  unsigned __int8 v2; // al
  __int16 v3; // ax
  __int16 v4; // ax
  __int16 v5; // ax
  int v6; // ecx

  if ( *(_BYTE *)(a2 + 12) != 0 )
  {
    if ( *(_BYTE *)(a2 + 12) != 1 )
      goto LABEL_9;
  }
  else
  {
    LOWORD(a1) = *(unsigned __int8 *)(a2 + 97);
    v3 = a1 + (*(unsigned __int8 *)(a2 + 104) << 8);
    if ( v3 != 0 )
    {
      v4 = v3 - 1;
      *(_BYTE *)(a2 + 104) = HIBYTE(v4);
      *(_BYTE *)(a2 + 97) = v4;
      goto LABEL_9;
    }
    *(_BYTE *)(a2 + 12) = 1;
  }
  *(_BYTE *)(a2 + 100) += *(_BYTE *)(a2 + 99);
  LOBYTE(a1) = *(_BYTE *)(a2 + 100);
  v2 = *(_BYTE *)(a2 + 98);
  if ( v2 <= (unsigned __int8)a1 )
  {
    *(_BYTE *)(a2 + 100) = v2;
    *(_BYTE *)(a2 + 12) = 2;
  }
  *(_BYTE *)(a2 + 14) |= 1u;
LABEL_9:
  v5 = *(unsigned __int8 *)(a2 + 11);
  if ( *(_BYTE *)(a2 + 11) != 0 )
  {
    if ( --v5 == 0 )
    {
      v5 = sub_352DD(a1, 0xFFFF);
      v6 = *(_DWORD *)(a2 + 44);
      *(_WORD *)(a2 + 20) = (__int16)((v5 >> 1) * *(unsigned __int8 *)(v6 + 10)) >> 2;
      LOBYTE(v5) = 64 - *(_BYTE *)(v6 + 7);
      *(_BYTE *)(a2 + 14) |= 4u;
    }
    *(_BYTE *)(a2 + 11) = v5;
  }
  return v5;
}

