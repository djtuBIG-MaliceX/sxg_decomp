// sub_1D288 @ 0x1d288 size 0x2db
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1D288(unsigned __int8 a1)
{
  unsigned __int16 v1; // dx
  int result; // eax
  float v3; // eax
  __int16 v4; // ax
  int v5; // eax
  __int16 v6; // cx
  void *v7; // [esp-4h] [ebp-Ch]

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  result = a1;
  switch ( a1 )
  {
    case 0u:
      sub_1D0AE();
      sub_1F0F9(
        (unsigned __int16)word_CBB66,
        word_CBB54,
        (unsigned __int16)word_4BE48[6 * BYTE2(dword_CB909) + (unsigned __int16)dword_CBB50],
        0,
        &unk_482F0,
        &unk_482E8);
      sub_1F243(14, byte_48314);
      sub_1F27F(14, ";2:1908/7'6&5%-");
      sub_1F243(16, &unk_482F0);
      result = sub_1F27F(8, &unk_482E8);
      break;
    case 1u:
    case 3u:
      sub_1D0AE();
      sub_1F243(14, byte_48314);
      result = sub_1F27F(14, ";2:1908/7'6&5%-");
      break;
    case 2u:
      v4 = (unsigned __int8)byte_48340[(unsigned __int16)word_CBB54];
      word_CBB08 = v4 + dword_CBB0A;
      word_CBAF6 = HIWORD(dword_CBB0A) + v4;
      sub_1F27F(2, &unk_48326);
      sub_1F0F9(
        (unsigned __int16)word_CBB66,
        word_CBB54,
        (unsigned __int16)word_4BE48[6 * BYTE2(dword_CB909) + (unsigned __int16)dword_CBB50],
        0,
        &unk_482F0,
        &unk_482E8);
      result = sub_1F27F(1, &unk_482EF);
      break;
    case 4u:
      word_CBA1C = sub_1EE34((unsigned __int16)dword_CBB58);
      result = sub_1F243(1, &unk_48300);
      break;
    case 5u:
      result = sub_1F3C6(
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(BYTE2(dword_CBB58)),
                 COERCE_FLOAT(64),
                 0.0,
                 (int)&unk_482B4);
      break;
    case 6u:
      LODWORD(v3) = (unsigned __int8)word_CBB5C;
      v7 = &unk_482B8;
      goto LABEL_15;
    case 9u:
      v5 = 2 * v1;
      v6 = *(_WORD *)((char *)&unk_4BB18 - v5);
      LOWORD(v5) = *(__int16 *)((char *)word_4BA18 + v5);
      word_CBA72 = v6;
      word_CBA6A = v6;
      word_CBA74 = v5;
      word_CBA6E = v5;
      sub_1F243(2, &unk_48328);
      result = sub_1F243(2, &unk_4832C);
      break;
    case 0xAu:
      sub_1D0AE();
      result = sub_1F243(14, byte_48314);
      break;
    case 0xBu:
      sub_1F0F9(
        (unsigned __int16)word_CBB66,
        word_CBB54,
        (unsigned __int16)word_4BE48[6 * BYTE2(dword_CB909) + (unsigned __int16)dword_CBB50],
        0,
        &unk_482F0,
        &unk_482E8);
      result = sub_1F243(16, &unk_482F0);
      break;
    case 0xCu:
      LODWORD(v3) = (unsigned __int8)byte_48333[(unsigned __int16)word_CBB68];
      v7 = &unk_482BC;
LABEL_15:
      result = sub_1F3C6(COERCE_FLOAT(1), 0.0, v3, COERCE_FLOAT(64), 0.0, (int)v7);
      break;
    case 0xFFu:
      byte_CBB93 = 1;
      sub_1D288(0);
      sub_1D288(2);
      sub_1D288(4);
      sub_1D288(5);
      sub_1D288(6);
      sub_1D288(9);
      result = sub_1D288(12);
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
      break;
    default:
      return result;
  }
  return result;
}

