// sub_1B394 @ 0x1b394 size 0x292
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1B394(unsigned __int8 a1)
{
  unsigned __int16 v1; // dx
  int result; // eax
  int v3; // eax
  __int16 v4; // cx
  void *v5; // [esp+0h] [ebp-8h]
  float v6; // [esp+0h] [ebp-8h]

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  result = 255;
  switch ( a1 )
  {
    case 0u:
      word_CBAE0 = dword_CBB04 + sub_1EE5C(dword_CBB50);
      result = sub_1F27F(1, "()34;-.89");
      break;
    case 1u:
      word_CBA66 = sub_1EE34(HIWORD(dword_CBB50));
      v5 = &unk_48210;
      goto LABEL_15;
    case 2u:
      LOWORD(dword_CBAEA) = HIWORD(dword_CBB04) + sub_1EE5C(word_CBB54);
      result = sub_1F27F(1, "-.89");
      break;
    case 3u:
      word_CBA6E = sub_1EE34((unsigned __int16)word_CBB56);
      v5 = &unk_48211;
LABEL_15:
      result = sub_1F243(1, v5);
      break;
    case 4u:
      sub_20102(0.0, COERCE_FLOAT((unsigned __int8)dword_CBB58), 64, (int)&unk_481E0);
      result = sub_20102(0.0, COERCE_FLOAT((unsigned __int8)dword_CBB58), 64, (int)&unk_481E4);
      break;
    case 5u:
      word_CBAF6 = dword_CBB04 + sub_1EE5C(SHIWORD(dword_CBB58));
      result = sub_1F27F(1, "34;-.89");
      break;
    case 6u:
      word_CBB00 = HIWORD(dword_CBB04) + sub_1EE5C(word_CBB5C);
      result = sub_1F27F(1, "89");
      break;
    case 7u:
    case 9u:
      v3 = v1;
      v4 = *(_WORD *)((char *)&unk_4BB18 - v3 * 2);
      word_CBA82 = word_4BA18[v3];
      word_CBA78 = word_CBA82;
      word_CBA80 = v4;
      word_CBA74 = v4;
      v6 = (double)word_CBA82 * flt_4B710[(unsigned __int16)word_CBB5E];
      word_CBA86 = sub_27FAD(v6);
      word_CBA7A = word_CBA86;
      result = sub_1F243(6, &unk_48224);
      break;
    case 0xCu:
    case 0xDu:
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(2),
        COERCE_FLOAT((unsigned __int8)word_CBB68),
        COERCE_FLOAT(byte_CBB6A),
        0.0,
        (int)&unk_481D0);
      result = sub_1F3C6(
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(2),
                 COERCE_FLOAT((unsigned __int8)word_CBB68),
                 COERCE_FLOAT(byte_CBB6A),
                 0.0,
                 (int)&unk_481D8);
      break;
    case 0xEu:
    case 0xFu:
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(3),
        COERCE_FLOAT((unsigned __int8)word_CBB6C),
        COERCE_FLOAT(byte_CBB6E),
        0.0,
        (int)&unk_481D4);
      result = sub_1F3C6(
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(3),
                 COERCE_FLOAT((unsigned __int8)word_CBB6C),
                 COERCE_FLOAT(byte_CBB6E),
                 0.0,
                 (int)&unk_481DC);
      break;
    case 0xFFu:
      HIWORD(dword_CBB04) = (0xFFFF - (unsigned __int16)word_CB90E) / 2 + 1;
      byte_CBB93 = 1;
      sub_1B394(0);
      sub_1B394(1);
      sub_1B394(2);
      sub_1B394(3);
      sub_1B394(4);
      sub_1B394(5);
      sub_1B394(6);
      sub_1B394(7);
      sub_1B394(12);
      result = sub_1B394(14);
      byte_CBB93 = 0;
      break;
    default:
      return result;
  }
  return result;
}

