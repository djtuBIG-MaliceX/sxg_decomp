// sub_1AB44 @ 0x1ab44 size 0x311
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1AB44(float a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  bool v3; // zf
  __int16 v4; // cx
  __int16 v5; // ax
  __int16 v6; // ax
  int v7; // ecx
  int v8; // eax
  char v9; // [esp+14h] [ebp+4h]

  while ( 1 )
  {
    if ( word_CBB82 == 1 )
      v1 = 127;
    else
      v1 = dword_CBB62;
    result = LOBYTE(a1);
    if ( LOBYTE(a1) == 255 )
    {
      byte_CBB93 = 1;
      sub_1AB44(0.0);
      sub_1AB44(COERCE_FLOAT(1));
      sub_1AB44(COERCE_FLOAT(2));
      sub_1AB44(COERCE_FLOAT(3));
      result = sub_1AB44(COERCE_FLOAT(13));
      byte_CBB93 = 0;
      return result;
    }
    if ( LOBYTE(a1) > 6u )
      break;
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
      v9 = BYTE2(dword_CBB50);
      sub_202BF(SBYTE2(dword_CBB50), &unk_481F1);
      return sub_202BF(v9, &unk_481F4);
    }
    if ( LOBYTE(a1) == 2 )
    {
      word_CBA6E = sub_1EE34((unsigned __int16)word_CBB54);
      word_CBA66 = word_CBA6E;
      return sub_1F243(2, &unk_48210);
    }
    result = LOBYTE(a1) - 3;
    v3 = LOBYTE(a1) == 3;
LABEL_16:
    if ( !v3 )
      return result;
    v4 = sub_1EE5C(word_4BB20[(unsigned __int16)word_CBB56]);
    v5 = dword_CBB04;
    word_CBAE0 = dword_CBB04 + v4 + 1;
    word_CBAE2 = dword_CBB04 + v4 + 2;
    if ( word_CBB6C != 0 )
    {
      word_CBA64 = 0;
      v5 = (0xFFFF - (unsigned __int16)word_CB90E) / 2 + 1;
      HIWORD(dword_CBB04) = v5;
    }
    else
    {
      word_CBA64 = 512;
      HIWORD(dword_CBB04) = 0;
    }
    v6 = v4 + v5;
    LOWORD(dword_CBAEA) = v6 + 1;
    HIWORD(dword_CBAEA) = v6 + 2;
    sub_1F243(1, &unk_48220);
    sub_1F27F(2, "()34;-.89");
    sub_1F27F(3, ";-.89");
    sub_1AB44(COERCE_FLOAT(5));
    sub_1AB44(COERCE_FLOAT(7));
    LOBYTE(a1) = 9;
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
  if ( LOBYTE(a1) != 9 )
  {
    if ( LOBYTE(a1) == 13 )
      return sub_2028B(byte_CBB6A, &unk_481EA);
    v3 = LOBYTE(a1) == 14;
    goto LABEL_16;
  }
  v7 = v1;
  LOWORD(v8) = *(_WORD *)((char *)&unk_4BA10 - v7 * 2);
  if ( word_CBB6C == 1 )
    v8 = 7 * (__int16)v8 / 10;
  word_CBA80 = v8;
  word_CBA74 = v8;
  LOWORD(v8) = word_4B910[v7];
  if ( word_CBB6C == 0 && word_CBB82 == 0 )
    v8 = 7 * (__int16)v8 / 10;
  word_CBA82 = sub_1EF28(v8);
  word_CBA78 = word_CBA82;
  sub_1F243(2, &unk_48224);
  return sub_1F243(2, &unk_48227);
}

