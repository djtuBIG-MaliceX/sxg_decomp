// sub_1C8BD @ 0x1c8bd size 0x38d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1C8BD(unsigned __int8 a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  __int16 v3; // ax
  __int16 v4; // ax
  __int16 v5; // ax
  int v6; // esi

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
        (int)&unk_48274);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(3),
               COERCE_FLOAT((unsigned __int8)word_CBB5E),
               COERCE_FLOAT(byte_CBB60),
               0.0,
               (int)&unk_4827C);
    }
    else if ( a1 != 0 )
    {
      if ( a1 <= 2u )
      {
        word_CBA4A = ((unsigned __int16)word_CBB54 << 9) / 127;
        word_CBA14 = word_CBA4A;
        word_CBA4C = HIWORD(dword_CBB50) * (512 - (unsigned __int16)word_CBA4A) / 127;
        word_CBA16 = word_CBA4C;
        sub_1F243(2, &unk_48288);
        return sub_1F243(2, &unk_48284);
      }
      else if ( a1 == 3 )
      {
        word_CBA1E = sub_1EE34((unsigned __int16)word_CBB56);
        return sub_1F243(1, &unk_4828E);
      }
      else if ( a1 > 4u && a1 <= 6u )
      {
        sub_1F3C6(
          COERCE_FLOAT(1),
          COERCE_FLOAT(2),
          COERCE_FLOAT(BYTE2(dword_CBB58)),
          COERCE_FLOAT((unsigned __int8)word_CBB5C),
          0.0,
          (int)&unk_48270);
        return sub_1F3C6(
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(2),
                 COERCE_FLOAT(BYTE2(dword_CBB58)),
                 COERCE_FLOAT((unsigned __int8)word_CBB5C),
                 0.0,
                 (int)&unk_48278);
      }
    }
    else
    {
      return sub_20264(dword_CBB50, &unk_4827F);
    }
    return result;
  }
  if ( a1 == 9 )
  {
    v6 = v1;
    word_CBA5C = *(_WORD *)((char *)&unk_4BA10 - v6 * 2);
    word_CBA54 = word_CBA5C;
    word_CBA5E = word_4B910[v6];
    sub_1F243(1, &unk_48298);
    sub_1F243(2, &unk_4829C);
    if ( HIWORD(dword_CBB62) >= 9u )
    {
      word_CBA5A = word_4B910[v6];
      return sub_1F243(1, &unk_4829B);
    }
    else
    {
      word_CBA58 = word_4B910[v6];
      return sub_1F243(1, &unk_4829A);
    }
  }
  if ( a1 == 10 )
  {
    if ( HIWORD(dword_CBB62) <= 6u )
    {
      v4 = word_4B910[v1];
      word_CBA06 = 512;
      word_CBA0C = 512;
      word_CBA08 = 0;
      word_CBA0A = 0;
      word_CBA10 = 0;
      word_CBA58 = v4;
      word_CBA5A = 0;
LABEL_35:
      sub_1F243(4, &unk_48290);
      sub_1F243(1, &unk_48295);
      return sub_1F243(2, &unk_4829A);
    }
    if ( HIWORD(dword_CBB62) == 7 )
    {
      word_CBA08 = 512;
      word_CBA0A = 0;
    }
    else
    {
      if ( HIWORD(dword_CBB62) != 8 )
      {
        if ( HIWORD(dword_CBB62) == 9 )
        {
          word_CBA08 = 512;
          word_CBA0A = 0;
        }
        else
        {
          word_CBA08 = 0;
          word_CBA0A = 512;
        }
        v5 = word_4B910[v1];
        word_CBA0C = 0;
        word_CBA10 = 512;
        word_CBA58 = 0;
        word_CBA5A = v5;
        goto LABEL_34;
      }
      word_CBA08 = 0;
      word_CBA0A = 512;
    }
    v3 = word_4B910[v1];
    word_CBA0C = 512;
    word_CBA10 = 0;
    word_CBA58 = v3;
    word_CBA5A = 0;
LABEL_34:
    word_CBA06 = 0;
    goto LABEL_35;
  }
  result = a1 - 255;
  if ( a1 == 255 )
  {
    byte_CBB93 = 1;
    sub_1C8BD(0);
    sub_1C8BD(1);
    sub_1C8BD(3);
    sub_1C8BD(5);
    sub_1C8BD(7);
    sub_1C8BD(9);
    result = sub_1C8BD(10);
    if ( word_CBB82 == 1 )
    {
      word_CBA1A = 512;
      word_CBA18 = 512;
    }
    else
    {
      word_CBA1A = 256;
      word_CBA18 = 256;
    }
    byte_CBB93 = 0;
  }
  return result;
}

