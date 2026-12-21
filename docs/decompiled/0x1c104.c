// sub_1C104 @ 0x1c104 size 0x26e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1C104(float a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  __int16 v3; // cx
  int v4; // eax
  char v5; // [esp+Ch] [ebp+8h]
  char v6; // [esp+Ch] [ebp+8h]

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  result = LOBYTE(a1);
  if ( LOBYTE(a1) > 8u )
  {
    if ( LOBYTE(a1) == 9 )
    {
      v4 = 2 * v1;
      v3 = *(_WORD *)((char *)&unk_4BA10 - v4);
      LOWORD(v4) = *(__int16 *)((char *)word_4B910 + v4);
      word_CBA80 = v3;
      word_CBA74 = v3;
      if ( word_CBB82 == 0 )
        v4 = 7 * (__int16)v4 / 10;
      word_CBA86 = sub_1EF28(v4);
      word_CBA7C = word_CBA86;
      word_CBA84 = word_CBA86;
      word_CBA82 = word_CBA86;
      word_CBA7A = word_CBA86;
      word_CBA78 = word_CBA86;
      sub_1F243(6, &unk_48224);
      sub_1F243(1, &unk_4822B);
      return sub_1F243(1, &unk_4822D);
    }
    else if ( LOBYTE(a1) == 255 )
    {
      byte_CBB93 = 1;
      sub_1C104(0.0);
      sub_1C104(COERCE_FLOAT(1));
      sub_1C104(COERCE_FLOAT(5));
      sub_1C104(COERCE_FLOAT(7));
      result = sub_1C104(COERCE_FLOAT(9));
      byte_CBB93 = 0;
    }
  }
  else if ( LOBYTE(a1) >= 7u )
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
  else if ( LOBYTE(a1) != 0 )
  {
    if ( LOBYTE(a1) == 1 )
    {
      if ( HIWORD(dword_CBB50) >= 0x20u )
        v5 = 127;
      else
        v5 = 4 * BYTE2(dword_CBB50);
      sub_1BC23((unsigned __int8 *)&unk_481F0, v5);
      sub_1BC23((unsigned __int8 *)&unk_481F3, v5);
      sub_1BC23((unsigned __int8 *)&unk_481F6, v5);
      v6 = BYTE2(dword_CBB50) >> 1;
      sub_202BF(BYTE2(dword_CBB50) >> 1, &unk_481F1);
      sub_202BF(v6, &unk_481F4);
      sub_202BF(v6, &unk_481F7);
      return sub_202BF(v6, &unk_481F9);
    }
    else if ( LOBYTE(a1) > 4u && LOBYTE(a1) <= 6u )
    {
      LOBYTE(a1) = word_CBB82 != 0 ? 19 : 2;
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
  }
  else
  {
    sub_20264(dword_CBB50, &unk_481E6);
    sub_1BDAF(byte_48200);
    sub_1BDAF(byte_48204);
    sub_1BDAF(byte_48208);
    return sub_1BDAF(byte_4820C);
  }
  return result;
}

