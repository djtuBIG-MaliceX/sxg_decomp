// sub_19723 @ 0x19723 size 0x316
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_19723(unsigned __int8 a1)
{
  int result; // eax
  int v2; // esi
  int v3; // ecx
  char *v4; // eax
  int v5; // edx
  int v6; // ecx
  char v7; // bl
  int v8; // edx
  int v9; // ecx
  __int16 v10; // si
  __int16 v11; // [esp-4h] [ebp-10h]
  _BYTE v12[8]; // [esp+4h] [ebp-8h] BYREF

  if ( a1 == 255 )
  {
    byte_CBB93 = 1;
    sub_19723(0);
    sub_19723(1);
    sub_19723(2);
    sub_19723(3);
    sub_19723(4);
    sub_19723(11);
    sub_19723(12);
    result = sub_19723(14);
    byte_CBB93 = 0;
    return result;
  }
  if ( a1 > 4u )
  {
    switch ( a1 )
    {
      case 0xAu:
        goto LABEL_23;
      case 0xBu:
        sub_1F0F9(
          (unsigned __int16)dword_CBB26,
          word_CBB12,
          (unsigned __int16)word_4BE20[(unsigned __int8)dword_CB909],
          12,
          ",+*);:98HGFETSRQ",
          &unk_48124);
        sub_1ECA6((unsigned __int16)dword_CBB26, (unsigned __int16)word_4BE20[(unsigned __int8)dword_CB909]);
        return sub_1F243(16, ",+*);:98HGFETSRQ");
      case 0xCu:
        v9 = HIWORD(dword_CBB26);
        word_CB950 = (*(__int16 *)((char *)&unk_4BB18 - v9 * 2)
                    * (unsigned __int8)byte_4C488[(unsigned __int8)dword_CB909]) >> 8;
        word_CB946 = word_CB950;
        word_CB958 = word_4BA18[v9];
        word_CB956 = word_CB958;
        word_CB954 = word_CB958;
        word_CB952 = word_CB958;
        word_CB94E = word_CB958;
        word_CB94C = word_CB958;
        word_CB94A = word_CB958;
        word_CB948 = word_CB958;
        return sub_1F243(10, &unk_48130);
      default:
        result = a1 - 14;
        if ( a1 == 14 )
        {
          word_CB976 = sub_1EE34((unsigned __int16)word_CBB2C);
          return sub_1F243(1, &unk_4813A);
        }
        break;
    }
  }
  else
  {
    if ( a1 == 4 )
      return sub_1F3C6(COERCE_FLOAT(1), 0.0, COERCE_FLOAT(byte_CBB18), COERCE_FLOAT(64), 0.0, (int)&unk_48104);
    if ( a1 == 0 )
    {
      sub_1EB6C(word_CBB10[0], (unsigned __int16)word_4BE20[(unsigned __int8)dword_CB909], &unk_48118);
      return sub_1F243(12, &unk_48118);
    }
    if ( a1 != 1 )
    {
      if ( a1 != 2 )
      {
        result = a1 - 3;
        if ( a1 == 3 )
          return sub_1F3C6(
                   COERCE_FLOAT(1),
                   COERCE_FLOAT(1),
                   COERCE_FLOAT(byte_CBB16),
                   COERCE_FLOAT((unsigned __int8)(byte_4813C[(unsigned __int8)dword_CB909] + 64)),
                   0.0,
                   (int)&unk_48100);
        return result;
      }
LABEL_23:
      v10 = dword_CBAB2 + sub_1EE5C(word_4BC20[(unsigned __int16)word_CBB14]);
      v11 = word_4BC20[(unsigned __int16)word_CBB24];
      word_CBB0E = v10;
      word_CBAA0 = v10 + sub_1EE5C(v11);
      return sub_1F27F(2, &unk_4812D);
    }
    sub_1EF4F(word_CBB12, (unsigned __int16)word_4BE20[(unsigned __int8)dword_CB909], &unk_48108);
    v2 = 4;
    v3 = 0;
    v4 = (char *)&unk_4810B;
    do
    {
      v5 = (unsigned __int16)v3;
      v6 = v3 + 1;
      v12[v5] = *(v4 - 1);
      v7 = *v4;
      v8 = (unsigned __int16)v6;
      v3 = v6 + 1;
      v4 += 4;
      --v2;
      v12[v8] = v7;
    }
    while ( v2 != 0 );
    sub_1F27F(8, v12);
    sub_1F0F9(
      (unsigned __int16)dword_CBB26,
      word_CBB12,
      (unsigned __int16)word_4BE20[(unsigned __int8)dword_CB909],
      12,
      ",+*);:98HGFETSRQ",
      &unk_48124);
    sub_1ECA6((unsigned __int16)dword_CBB26, (unsigned __int16)word_4BE20[(unsigned __int8)dword_CB909]);
    return sub_1F27F(1, &unk_4812B);
  }
  return result;
}

