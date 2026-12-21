// sub_3971D @ 0x3971d size 0x193
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_3971D@<al>(int a1@<esi>, unsigned __int8 a2, char a3)
{
  char v3; // bl
  char v4; // al
  unsigned __int8 v5; // cl
  unsigned __int8 v6; // al
  __int16 v7; // cx
  unsigned __int16 v8; // ax
  char v9; // cl
  char v10; // al
  char v11; // al
  char v13; // [esp+Bh] [ebp-1h]

  v3 = *(_BYTE *)(a1 + 221);
  if ( a3 != 2 )
  {
    v13 = *(_BYTE *)(a1 + 46);
    sub_3CDAB(&unk_51684, a1, 41);
    sub_3CDAB(&unk_516B0, a1 + 41, 63);
    if ( byte_CF240 == 1 )
      *(_BYTE *)(a1 + 46) = v13;
    *(_BYTE *)(a1 + 4) = (v3 & 0xF0) + byte_51720[v3 & 0xF];
    *(_BYTE *)(a1 + 57) = byte_51730[16 * a2 + (v3 & 0xF)];
    *(_BYTE *)(a1 + 1) = (v3 & 0xF) != 0 ? 0 : 0x7F;
    if ( a2 == 2 && (v3 & 0xF) == 0 )
      *(_BYTE *)(a1 + 6) = 0;
  }
  v4 = *(_BYTE *)(a1 + 1);
  *(_BYTE *)(a1 + 194) = 0;
  *(_BYTE *)(a1 + 195) = 0;
  *(_WORD *)(a1 + 186) = 0;
  *(_BYTE *)(a1 + 183) = 0;
  *(_BYTE *)(a1 + 104) = v4;
  *(_BYTE *)(a1 + 105) = *(_BYTE *)(a1 + 2);
  *(_BYTE *)(a1 + 106) = *(_BYTE *)(a1 + 3);
  *(_BYTE *)(a1 + 193) = 60;
  memset((void *)(a1 + 112), 0, 0x3Cu);
  *(_WORD *)(a1 + 172) = 0;
  if ( a3 != 2 )
  {
    v5 = *(_BYTE *)(a1 + 221);
    v6 = v5 >> 4;
    v7 = v5 & 0xF;
    if ( v7 != 0 )
      v8 = 2 * v6 + 1;
    else
      v8 = 2 * v6;
    if ( v7 == 0 )
    {
      if ( byte_CF1E0 != 0 )
      {
        if ( v8 >= 8u )
          v9 = 0;
        else
          v9 = v8 + 1;
        *(_BYTE *)(a1 + 7) = v9 + 1;
      }
      else
      {
        *(_BYTE *)(a1 + 7) = 2;
      }
    }
    if ( v8 >= 8u )
      v10 = 0;
    else
      v10 = v8 + 1;
    *(_BYTE *)(a1 + 253) = v10 + 1;
    sub_39639(a1);
    sub_3489F((_BYTE *)a1);
    v11 = *(_BYTE *)(a1 + 7);
    *(_BYTE *)(a1 + 255) = 0;
    *(_BYTE *)(a1 + 256) = 0;
    *(_BYTE *)(a1 + 257) = 0;
    *(_BYTE *)(a1 + 261) = 0;
    *(_BYTE *)(a1 + 262) = 0;
    *(_BYTE *)(a1 + 263) = 0;
    *(_BYTE *)(a1 + 264) = 0;
    *(_BYTE *)(a1 + 254) = v11;
    *(_BYTE *)(a1 + 260) = 127;
  }
  sub_394A5(a1);
  return sub_395DE(a1);
}

