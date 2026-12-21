// sub_1DA8B @ 0x1da8b size 0x366
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1DA8B(unsigned __int8 a1)
{
  unsigned __int16 v1; // dx
  int result; // eax
  int v3; // ecx
  char *v4; // eax
  int i; // esi
  int v6; // edx
  int v7; // ecx
  char v8; // bl
  int v9; // edx
  int v10; // eax
  __int16 v11; // cx
  int v12; // ecx
  __int16 v13; // si
  __int16 v14; // [esp-8h] [ebp-18h]
  _BYTE v15[8]; // [esp+8h] [ebp-8h] BYREF

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  if ( a1 == 255 )
  {
    byte_CBB93 = 1;
    sub_1DA8B(0);
    sub_1DA8B(1);
    sub_1DA8B(2);
    sub_1DA8B(3);
    sub_1DA8B(4);
    sub_1DA8B(9);
    sub_1DA8B(11);
    sub_1DA8B(12);
    result = sub_1DA8B(14);
    if ( word_CBB82 == 1 )
    {
      word_CB9EC = 512;
      word_CB9EA = 512;
    }
    else
    {
      word_CB9EC = 256;
      word_CB9EA = 256;
    }
    byte_CBB93 = 0;
  }
  else if ( a1 > 9u )
  {
    switch ( a1 )
    {
      case 0xAu:
        goto LABEL_29;
      case 0xBu:
        sub_1F0F9(
          (unsigned __int16)word_CBB66,
          SHIWORD(dword_CBB50),
          (unsigned __int16)word_4BE20[BYTE2(dword_CB909)],
          12,
          &unk_48688,
          &unk_48680);
        return sub_1F243(16, &unk_48688);
      case 0xCu:
        v12 = (unsigned __int16)word_CBB68;
        word_CBA50 = (*(__int16 *)((char *)&unk_4BB18 - v12 * 2) * (unsigned __int8)byte_4C488[BYTE2(dword_CB909)]) >> 8;
        word_CBA36 = word_CBA50;
        word_CBA4E = word_4BA18[v12];
        word_CBA4C = word_CBA4E;
        word_CBA4A = word_CBA4E;
        word_CBA48 = word_CBA4E;
        word_CBA34 = word_CBA4E;
        word_CBA32 = word_CBA4E;
        word_CBA30 = word_CBA4E;
        word_CBA2E = word_CBA4E;
        return sub_1F243(10, &unk_4869C);
      default:
        result = a1 - 14;
        if ( a1 == 14 )
        {
          word_CB9FA = sub_1EE34((unsigned __int16)word_CBB6C);
          return sub_1F243(1, &unk_486A6);
        }
        break;
    }
  }
  else
  {
    if ( a1 == 9 )
    {
      v10 = 2 * v1;
      v11 = *(_WORD *)((char *)&unk_4BB18 - v10);
      LOWORD(v10) = *(__int16 *)((char *)word_4BA18 + v10);
      word_CBA68 = v11;
      word_CBA82 = v11;
      word_CBA6C = v10;
      word_CBA86 = v10;
      sub_1F243(1, &unk_486AC);
      sub_1F243(1, &unk_486AE);
      return sub_1F243(2, &unk_486B1);
    }
    if ( a1 == 0 )
    {
      sub_1EB6C(dword_CBB50, (unsigned __int16)word_4BE20[BYTE2(dword_CB909)], &unk_48674);
      return sub_1F243(12, &unk_48674);
    }
    if ( a1 != 1 )
    {
      if ( a1 != 2 )
      {
        if ( a1 == 3 )
          return sub_1F3C6(
                   COERCE_FLOAT(1),
                   COERCE_FLOAT(1),
                   COERCE_FLOAT((unsigned __int8)word_CBB56),
                   COERCE_FLOAT(64),
                   0.0,
                   (int)&unk_48650);
        result = a1 - 4;
        if ( a1 == 4 )
          return sub_1F3C6(
                   COERCE_FLOAT(1),
                   0.0,
                   COERCE_FLOAT((unsigned __int8)dword_CBB58),
                   COERCE_FLOAT(64),
                   0.0,
                   (int)&unk_48654);
        return result;
      }
LABEL_29:
      v13 = word_CBADE + sub_1EE5C(word_4BC20[(unsigned __int16)word_CBB54]);
      v14 = word_4BC20[HIWORD(dword_CBB62)];
      word_CBAE4 = v13;
      word_CBAD8 = v13 + sub_1EE5C(v14);
      return sub_1F27F(2, &unk_48699);
    }
    sub_1EF4F(SHIWORD(dword_CBB50), (unsigned __int16)word_4BE20[BYTE2(dword_CB909)], &unk_48664);
    v3 = 0;
    v4 = (char *)&unk_48667;
    for ( i = 4; i != 0; --i )
    {
      v6 = (unsigned __int16)v3;
      v7 = v3 + 1;
      v15[v6] = *(v4 - 1);
      v8 = *v4;
      v9 = (unsigned __int16)v7;
      v3 = v7 + 1;
      v4 += 4;
      v15[v9] = v8;
    }
    sub_1F27F(8, v15);
    sub_1F0F9(
      (unsigned __int16)word_CBB66,
      SHIWORD(dword_CBB50),
      (unsigned __int16)word_4BE20[BYTE2(dword_CB909)],
      12,
      &unk_48688,
      &unk_48680);
    return sub_1F27F(1, &unk_48687);
  }
  return result;
}

