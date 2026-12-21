// sub_1B0F9 @ 0x1b0f9 size 0x29b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1B0F9(unsigned __int8 a1)
{
  unsigned __int16 v1; // si
  int result; // eax
  int v3; // eax
  __int16 *v4; // ecx
  __int16 v5; // ax

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  result = a1;
  if ( a1 == 255 )
  {
    byte_CBB93 = 1;
    sub_1B0F9(0);
    sub_1B0F9(1);
    sub_1B0F9(2);
    sub_1B0F9(3);
    sub_1B0F9(4);
    sub_1B0F9(5);
    sub_1B0F9(9);
    sub_1B0F9(12);
    result = sub_1B0F9(14);
    byte_CBB93 = 0;
  }
  else if ( a1 > 4u )
  {
    if ( a1 == 5 )
    {
      sub_20102(0.0, COERCE_FLOAT(BYTE2(dword_CBB58)), 64, (int)&unk_481E0);
      return sub_20102(0.0, COERCE_FLOAT(BYTE2(dword_CBB58)), 64, (int)&unk_481E4);
    }
    else if ( a1 == 9 )
    {
      v3 = v1;
      v4 = (__int16 *)((char *)&unk_4BB18 - v3 * 2);
      v5 = word_4BA18[v3];
      word_CBA80 = *v4;
      word_CBA74 = word_CBA80;
      if ( word_CBB82 == 0 )
        v5 >>= 1;
      word_CBA86 = v5;
      word_CBA7A = v5;
      sub_1F243(1, &unk_48224);
      sub_1F243(2, &unk_48226);
      return sub_1F243(1, &unk_48229);
    }
    else if ( a1 > 0xBu )
    {
      if ( a1 <= 0xDu )
      {
        sub_1F3C6(
          COERCE_FLOAT(1),
          COERCE_FLOAT(2),
          COERCE_FLOAT((unsigned __int8)word_CBB68),
          COERCE_FLOAT(byte_CBB6A),
          0.0,
          (int)&unk_481D0);
        return sub_1F3C6(
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(2),
                 COERCE_FLOAT((unsigned __int8)word_CBB68),
                 COERCE_FLOAT(byte_CBB6A),
                 0.0,
                 (int)&unk_481D8);
      }
      else if ( a1 <= 0xFu )
      {
        sub_1F3C6(
          COERCE_FLOAT(1),
          COERCE_FLOAT(3),
          COERCE_FLOAT((unsigned __int8)word_CBB6C),
          COERCE_FLOAT(byte_CBB6E),
          0.0,
          (int)&unk_481D4);
        return sub_1F3C6(
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(3),
                 COERCE_FLOAT((unsigned __int8)word_CBB6C),
                 COERCE_FLOAT(byte_CBB6E),
                 0.0,
                 (int)&unk_481DC);
      }
    }
  }
  else if ( a1 == 4 )
  {
    word_CBA68 = ((125 * (dword_CBB58 - 64)) >> 5) & 0x3FF;
    word_CBA66 = word_CBA68;
    sub_1F243(1, &unk_48210);
    return sub_1F243(1, &unk_48212);
  }
  else if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      word_CBB00 = dword_CBB04 + sub_1EE5C(SHIWORD(dword_CBB50));
      return sub_1F27F(1, "89");
    }
    else if ( a1 == 2 )
    {
      word_CBAE0 = dword_CBB04 + sub_1EE5C(word_CBB54);
      return sub_1F27F(1, "()34;-.89");
    }
    else
    {
      result = a1 - 3;
      if ( a1 == 3 )
      {
        LOWORD(dword_CBAEA) = dword_CBB04 + sub_1EE5C(word_CBB56);
        return sub_1F27F(1, "-.89");
      }
    }
  }
  else
  {
    word_CBAF6 = dword_CBB04 + sub_1EE5C(dword_CBB50);
    return sub_1F27F(1, "34;-.89");
  }
  return result;
}

