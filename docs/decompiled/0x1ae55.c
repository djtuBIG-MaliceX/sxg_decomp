// sub_1AE55 @ 0x1ae55 size 0x26c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1AE55(unsigned __int8 a1)
{
  unsigned __int16 v1; // si
  int result; // eax
  int v3; // eax
  __int16 *v4; // ecx
  __int16 v5; // ax
  float v6; // [esp+0h] [ebp-Ch]

  if ( word_CBB82 == 1 )
    v1 = 127;
  else
    v1 = dword_CBB62;
  if ( a1 == 255 )
  {
    byte_CBB93 = 1;
    sub_1AE55(0);
    sub_1AE55(1);
    sub_1AE55(2);
    sub_1AE55(3);
    sub_1AE55(4);
    sub_1AE55(5);
    sub_1AE55(6);
    sub_1AE55(12);
    result = sub_1AE55(14);
    byte_CBB93 = 0;
  }
  else
  {
    result = (unsigned __int8)byte_1B0E9[a1];
    switch ( a1 )
    {
      case 0u:
        word_CBAF6 = dword_CBB04 + sub_1EE5C(dword_CBB50);
        result = sub_1F27F(1, "34;-.89");
        break;
      case 1u:
        LOWORD(dword_CBAEA) = dword_CBB04 + sub_1EE5C(SHIWORD(dword_CBB50));
        result = sub_1F27F(1, "-.89");
        break;
      case 2u:
        word_CBB00 = dword_CBB04 + sub_1EE5C(word_CBB54);
        result = sub_1F27F(1, "89");
        break;
      case 3u:
        word_CBAE0 = dword_CBB04 + sub_1EE5C(word_CBB56);
        result = sub_1F27F(1, "()34;-.89");
        break;
      case 4u:
        word_CBA66 = sub_1EE34((unsigned __int16)dword_CBB58);
        result = sub_1F243(1, &unk_48210);
        break;
      case 5u:
      case 9u:
        v3 = v1;
        v4 = (__int16 *)((char *)&unk_4BB18 - v3 * 2);
        v5 = word_4BA18[v3];
        word_CBA80 = *v4;
        word_CBA74 = word_CBA80;
        if ( word_CBB82 == 0 )
          v5 >>= 1;
        word_CBA82 = v5;
        word_CBA7A = v5;
        v6 = (double)v5 * flt_4B710[HIWORD(dword_CBB58)];
        word_CBA86 = sub_27FAD(v6);
        word_CBA7C = word_CBA86;
        sub_1F243(1, &unk_48224);
        sub_1F243(4, &unk_48226);
        result = sub_1F243(1, &unk_4822B);
        break;
      case 6u:
        result = sub_20102(0.0, COERCE_FLOAT((unsigned __int8)word_CBB5C), 64, (int)&unk_481E0);
        break;
      case 7u:
      case 8u:
      case 0xAu:
      case 0xBu:
        return result;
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
      default:
        result = 255;
        break;
    }
  }
  return result;
}

