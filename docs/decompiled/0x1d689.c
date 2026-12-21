// sub_1D689 @ 0x1d689 size 0x1d6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1D689(unsigned __int8 a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  int v3; // eax
  __int16 v4; // cx
  __int16 v5; // ax
  int v6; // [esp-14h] [ebp-1Ch]
  float v7; // [esp-10h] [ebp-18h]
  int v8; // [esp-Ch] [ebp-14h]
  void *v9; // [esp-4h] [ebp-Ch]
  __int16 v10; // [esp+10h] [ebp+8h]

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  result = a1;
  if ( a1 > 8u )
  {
    if ( a1 == 9 )
    {
      v3 = v1;
      v4 = *(_WORD *)((char *)&unk_4BA10 - v3 * 2);
      v5 = word_4B910[v3];
      word_CBA72 = v4;
      word_CBA6A = v4;
      v10 = v5;
      if ( word_CBB82 == 0 )
        v10 = v5 >> 1;
      word_CBA76 = sub_1EF28(v10);
      word_CBA70 = word_CBA76;
      sub_1F243(1, &unk_48328);
      sub_1F243(1, &unk_4832A);
      sub_1F243(1, &unk_4832C);
      return sub_1F243(1, &unk_4832E);
    }
    else if ( a1 == 10 )
    {
      return sub_1D597();
    }
    else
    {
      result = a1 - 255;
      if ( a1 == 255 )
      {
        byte_CBB93 = 1;
        if ( BYTE2(dword_CB909) == 5 )
        {
          sub_1F3C6(COERCE_FLOAT(1), COERCE_FLOAT(1), 0.0, COERCE_FLOAT(70), 0.0, (int)&unk_482B4);
          sub_1F3C6(COERCE_FLOAT(1), 0.0, COERCE_FLOAT(54), COERCE_FLOAT(70), 0.0, (int)&unk_482B8);
        }
        else
        {
          sub_1F3C6(COERCE_FLOAT(1), COERCE_FLOAT(1), COERCE_FLOAT(8), COERCE_FLOAT(70), 0.0, (int)&unk_482B4);
          sub_1F3C6(COERCE_FLOAT(1), 0.0, COERCE_FLOAT(44), COERCE_FLOAT(70), 0.0, (int)&unk_482B8);
        }
        sub_1D689(0);
        sub_1D689(1);
        sub_1D689(3);
        sub_1D689(6);
        sub_1D689(9);
        result = sub_1D689(10);
        byte_CBB93 = 0;
      }
    }
  }
  else if ( a1 >= 6u )
  {
    return sub_1F3C6(
             COERCE_FLOAT(2),
             COERCE_FLOAT(10),
             COERCE_FLOAT((unsigned __int8)word_CBB5C),
             COERCE_FLOAT((unsigned __int8)word_CBB5E),
             COERCE_FLOAT(byte_CBB60),
             (int)&unk_482C8);
  }
  else
  {
    if ( a1 == 0 )
      return sub_1D1C3(dword_CBB50, dword_CBB58);
    if ( a1 <= 2u )
    {
      v9 = &unk_482C4;
      v8 = (unsigned __int8)word_CBB54;
      LODWORD(v7) = BYTE2(dword_CBB50);
      v6 = 2;
    }
    else
    {
      if ( a1 != 3 )
      {
        if ( a1 != 4 )
          return result;
        return sub_1D1C3(dword_CBB50, dword_CBB58);
      }
      v9 = &unk_482C0;
      v8 = 67;
      LODWORD(v7) = (unsigned __int8)word_CBB56;
      v6 = 0;
    }
    return sub_1F3C6(COERCE_FLOAT(1), *(float *)&v6, v7, *(float *)&v8, 0.0, (int)v9);
  }
  return result;
}

