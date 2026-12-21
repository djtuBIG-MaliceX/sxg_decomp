// sub_1A801 @ 0x1a801 size 0x343
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1A801(float a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  __int16 v3; // si
  __int16 v4; // ax
  __int16 v5; // ax
  int v6; // ecx
  int v7; // eax
  int v8; // edi
  char v9; // [esp+10h] [ebp+4h]

  while ( 1 )
  {
    if ( word_CBB82 == 1 )
      v1 = 127;
    else
      v1 = dword_CBB62;
    result = LOBYTE(a1);
    if ( LOBYTE(a1) <= 6u )
    {
      if ( LOBYTE(a1) >= 5u )
      {
        if ( word_CBB82 != 0 || (LOBYTE(a1) = 2, word_CBB6C != 0) )
          LOBYTE(a1) = 19;
        sub_1F3C6(
          COERCE_FLOAT(1),
          a1,
          COERCE_FLOAT(BYTE2(dword_CBB58)),
          COERCE_FLOAT((unsigned __int8)word_CBB5C),
          0.0,
          (int)&unk_481D0);
        return sub_1F3C6(
                 COERCE_FLOAT(1),
                 a1,
                 COERCE_FLOAT(BYTE2(dword_CBB58)),
                 COERCE_FLOAT((unsigned __int8)word_CBB5C),
                 0.0,
                 (int)&unk_481D8);
      }
      if ( LOBYTE(a1) == 0 )
        return sub_20264(dword_CBB50, &unk_481E6);
      if ( LOBYTE(a1) == 1 )
      {
        v9 = 2 * BYTE2(dword_CBB50);
        sub_202BF(2 * BYTE2(dword_CBB50), &unk_481F1);
        sub_202BF(v9, &unk_481F4);
        sub_202BF(v9, &unk_481F7);
        return sub_202BF(v9, &unk_481F9);
      }
      if ( LOBYTE(a1) == 2 )
      {
        word_CBA6E = sub_1EE48((unsigned __int16)word_CBB54);
        word_CBA66 = word_CBA6E;
        return sub_1F243(2, &unk_48210);
      }
      result = LOBYTE(a1) - 3;
      if ( LOBYTE(a1) != 3 )
        return result;
      goto LABEL_15;
    }
    if ( LOBYTE(a1) < 7u )
      return result;
    if ( LOBYTE(a1) <= 8u )
    {
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(3),
        COERCE_FLOAT((unsigned __int8)word_CBB5E),
        COERCE_FLOAT(byte_CBB60),
        0.0,
        (int)&unk_481D4);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(3),
               COERCE_FLOAT((unsigned __int8)word_CBB5E),
               COERCE_FLOAT(byte_CBB60),
               0.0,
               (int)&unk_481DC);
    }
    if ( LOBYTE(a1) == 9 )
      break;
    if ( LOBYTE(a1) != 14 )
    {
      if ( LOBYTE(a1) == 255 )
      {
        byte_CBB93 = 1;
        sub_1A801(0.0);
        sub_1A801(COERCE_FLOAT(1));
        sub_1A801(COERCE_FLOAT(2));
        result = sub_1A801(COERCE_FLOAT(3));
        byte_CBB93 = 0;
      }
      return result;
    }
LABEL_15:
    v3 = sub_1EE5C(word_4BB20[(unsigned __int16)word_CBB56]);
    v4 = dword_CBB04;
    word_CBAE0 = dword_CBB04 + v3 + 1;
    word_CBAE2 = dword_CBB04 + v3 + 2;
    word_CBAF8 = dword_CBB04 + v3 + 66;
    word_CBAF6 = dword_CBB04 + v3 + 65;
    if ( word_CBB6C != 0 )
    {
      word_CBA64 = 0;
      v4 = (0xFFFF - (unsigned __int16)word_CB90E) / 2 + 1;
      HIWORD(dword_CBB04) = v4;
    }
    else
    {
      word_CBA64 = 512;
      HIWORD(dword_CBB04) = 0;
    }
    v5 = v3 + v4;
    LOWORD(dword_CBAEA) = v5 + 1;
    HIWORD(dword_CBAEA) = v5 + 2;
    word_CBB00 = v5 + 65;
    word_CBB02 = v5 + 66;
    sub_1F243(1, &unk_48220);
    sub_1F27F(4, "()34;-.89");
    sub_1F27F(5, ";-.89");
    sub_1A801(COERCE_FLOAT(5));
    sub_1A801(COERCE_FLOAT(7));
    LOBYTE(a1) = 9;
  }
  v6 = v1;
  LOWORD(v7) = *(_WORD *)((char *)&unk_4BA10 - v6 * 2);
  if ( word_CBB6C == 1 )
    v7 = 7 * (__int16)v7 / 10;
  LOWORD(v8) = word_4B910[v6];
  word_CBA80 = v7;
  word_CBA74 = v7;
  if ( word_CBB6C == 0 && word_CBB82 == 0 )
    v8 = 7 * (__int16)v8 / 10;
  word_CBA82 = sub_1EF28(v8);
  word_CBA78 = word_CBA82;
  if ( BYTE2(dword_CB909) >= 5u )
  {
    word_CBA86 = sub_1EF28(v8);
    word_CBA7A = word_CBA86;
  }
  return sub_1F243(6, &unk_48224);
}

