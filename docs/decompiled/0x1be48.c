// sub_1BE48 @ 0x1be48 size 0x2bc
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1BE48(unsigned __int8 a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  __int16 v3; // ax
  int v4; // eax
  __int16 *v5; // ecx
  __int16 v6; // ax
  char v7; // [esp+Ch] [ebp+8h]
  char v8; // [esp+Ch] [ebp+8h]
  __int16 v9; // [esp+Ch] [ebp+8h]

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  result = a1;
  if ( a1 > 6u )
  {
    if ( a1 >= 7u )
    {
      if ( a1 <= 8u )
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
      else if ( a1 == 9 )
      {
        v4 = v1;
        v5 = (__int16 *)((char *)&unk_4BA10 - v4 * 2);
        v6 = word_4B910[v4];
        word_CBA80 = *v5;
        word_CBA74 = word_CBA80;
        v9 = v6;
        if ( word_CBB82 == 0 )
          v9 = v6 >> 1;
        word_CBA84 = sub_1EF28(10 * v9 / 7);
        word_CBA82 = word_CBA84;
        word_CBA7A = word_CBA84;
        word_CBA78 = word_CBA84;
        sub_1F243(5, &unk_48224);
        return sub_1F243(1, &unk_4822D);
      }
      else if ( a1 == 255 )
      {
        byte_CBB93 = 1;
        sub_1BE48(0);
        sub_1BE48(1);
        sub_1BE48(2);
        sub_1BE48(5);
        sub_1BE48(7);
        result = sub_1BE48(9);
        byte_CBB93 = 0;
      }
    }
  }
  else if ( a1 >= 5u )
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
  else if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      v7 = (5 * *(int *)((char *)&dword_CBB50 + 2)) >> 2;
      sub_202BF(v7, &unk_481F1);
      sub_202BF(v7, &unk_481F4);
      sub_202BF(v7, &unk_481F7);
      v8 = (3 * *(int *)((char *)&dword_CBB50 + 2)) >> 3;
      sub_202BF(v8, &unk_481F2);
      sub_202BF(v8, &unk_481F5);
      return sub_202BF(v8, &unk_481F8);
    }
    else
    {
      result = a1 - 2;
      if ( a1 == 2 )
      {
        v3 = dword_CBB04 + sub_1EE5C(word_4BB20[(unsigned __int16)word_CBB54]);
        word_CBAE0 = v3 + 1;
        word_CBAE2 = v3 + 2;
        word_CBAF6 = v3 + 65;
        word_CBAF8 = v3 + 66;
        LOWORD(dword_CBAEA) = v3 + 129;
        HIWORD(dword_CBAEA) = v3 + 130;
        sub_1F27F(4, "()34;-.89");
        return sub_1F27F(2, "-.89");
      }
    }
  }
  else
  {
    sub_20264(dword_CBB50, &unk_481E6);
    sub_1BDAF(byte_48200);
    sub_1BDAF(byte_48204);
    return sub_1BDAF(byte_48208);
  }
  return result;
}

