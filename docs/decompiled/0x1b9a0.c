// sub_1B9A0 @ 0x1b9a0 size 0x1d3
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1B9A0(unsigned __int8 a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  int v3; // eax
  __int16 *v4; // ecx
  __int16 v5; // ax
  __int16 v6; // ax
  __int16 v7; // [esp+Ch] [ebp+8h]

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  result = a1;
  if ( a1 <= 8u )
  {
    if ( a1 >= 7u )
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
    if ( a1 == 0 )
    {
      word_CBAF6 = dword_CBB04 + sub_1EE5C(word_4BB20[(unsigned __int16)dword_CBB50]);
      return sub_1F27F(1, "34;-.89");
    }
    if ( a1 != 1 )
    {
      if ( a1 > 4u && a1 <= 6u )
      {
        sub_1F3C6(
          COERCE_FLOAT(1),
          COERCE_FLOAT(2),
          COERCE_FLOAT(BYTE2(dword_CBB58)),
          COERCE_FLOAT((unsigned __int8)word_CBB5C),
          0.0,
          (int)&unk_481D0);
        return sub_1F3C6(
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(2),
                 COERCE_FLOAT(BYTE2(dword_CBB58)),
                 COERCE_FLOAT((unsigned __int8)word_CBB5C),
                 0.0,
                 (int)&unk_481D8);
      }
      return result;
    }
  }
  else if ( a1 != 9 )
  {
    if ( a1 == 255 )
    {
      byte_CBB93 = 1;
      sub_1B9A0(0);
      sub_1B9A0(1);
      sub_1B9A0(5);
      result = sub_1B9A0(7);
      byte_CBB93 = 0;
    }
    return result;
  }
  v3 = v1;
  v4 = (__int16 *)((char *)&unk_4BA10 - v3 * 2);
  v5 = word_4B910[v3];
  word_CBA7E = *v4;
  word_CBA74 = word_CBA7E;
  v7 = v5;
  if ( word_CBB82 == 0 )
  {
    v7 = v5 >> 1;
    v5 >>= 1;
  }
  if ( v7 == 512 )
  {
    v5 = 511;
    v7 = 511;
  }
  v6 = -v5 & 0x3FF;
  if ( HIWORD(dword_CBB50) == 1 )
  {
    word_CBA7A = v6;
    v6 = v7;
  }
  else
  {
    word_CBA7A = v7;
  }
  word_CBA84 = v6;
  sub_1F243(1, &unk_48224);
  sub_1F243(1, &unk_48226);
  return sub_1F243(2, &unk_4822C);
}

