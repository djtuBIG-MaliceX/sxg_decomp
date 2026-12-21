// sub_1DDF1 @ 0x1ddf1 size 0x236
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1DDF1(unsigned __int8 a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  int v3; // eax
  __int16 v4; // cx
  float v5; // [esp+4h] [ebp-8h]
  void *v6; // [esp+4h] [ebp-8h]

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  result = a1;
  if ( a1 <= 6u )
  {
    if ( a1 >= 5u )
    {
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(2),
        COERCE_FLOAT(BYTE2(dword_CBB58)),
        COERCE_FLOAT((unsigned __int8)word_CBB5C),
        0.0,
        (int)&unk_48650);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(2),
               COERCE_FLOAT(BYTE2(dword_CBB58)),
               COERCE_FLOAT((unsigned __int8)word_CBB5C),
               0.0,
               (int)&unk_48658);
    }
    if ( a1 == 0 )
      return sub_20264(dword_CBB50, &unk_4865F);
    if ( a1 <= 2u )
    {
      word_CBA1E = word_486B8[(unsigned __int16)word_CBB54];
      word_CBA1C = HIWORD(dword_CBB50) * ((word_CBA1E - 512) & 0x3FF) / 127;
      sub_1F243(1, &unk_48661);
      return sub_1F243(1, &unk_48660);
    }
    if ( a1 != 3 )
      return result;
    if ( (unsigned __int16)word_CBB56 > 0xAu )
    {
      v5 = (float)(unsigned __int16)word_CBB56;
      sub_27FDC(-5120.0, v5);
      word_CBA3C = sub_27FAD(-5120.0) & 0x3FF;
      word_CBA22 = word_CBA3C;
    }
    else
    {
      word_CBA3C = 513;
      word_CBA22 = 513;
    }
    v6 = &unk_486A8;
    return sub_1F243(2, v6);
  }
  if ( a1 < 7u )
    return result;
  if ( a1 <= 8u )
  {
    sub_1F3C6(
      COERCE_FLOAT(1),
      COERCE_FLOAT(3),
      COERCE_FLOAT((unsigned __int8)word_CBB5E),
      COERCE_FLOAT(byte_CBB60),
      0.0,
      (int)&unk_48654);
    return sub_1F3C6(
             COERCE_FLOAT(1),
             COERCE_FLOAT(3),
             COERCE_FLOAT((unsigned __int8)word_CBB5E),
             COERCE_FLOAT(byte_CBB60),
             0.0,
             (int)&unk_4865C);
  }
  else
  {
    if ( a1 == 9 )
    {
      v3 = 2 * v1;
      v4 = *(_WORD *)((char *)&unk_4BA10 - v3);
      LOWORD(v3) = *(__int16 *)((char *)word_4B910 + v3);
      word_CBA66 = v4;
      word_CBA82 = v4;
      word_CBA6A = v3;
      word_CBA84 = v3;
      sub_1F243(2, &unk_486AC);
      v6 = &unk_486AF;
      return sub_1F243(2, v6);
    }
    if ( a1 == 255 )
    {
      byte_CBB93 = 1;
      sub_1DDF1(0);
      sub_1DDF1(1);
      sub_1DDF1(3);
      sub_1DDF1(5);
      sub_1DDF1(7);
      result = sub_1DDF1(9);
      byte_CBB93 = 0;
    }
  }
  return result;
}

