// sub_19A39 @ 0x19a39 size 0x888
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_19A39(unsigned __int8 a1)
{
  int result; // eax
  __int16 v2; // cx
  __int16 v3; // si
  int v4; // ecx
  __int16 v5; // cx
  __int16 v6; // cx
  char v7; // cl
  char v8; // al
  __int16 v9; // [esp-4h] [ebp-14h]

  result = a1;
  switch ( a1 )
  {
    case 0u:
      sub_1EBDA(word_CBB10[0], word_48176[6 * (unsigned __int8)byte_CBB95], dword_CBB1A, &unk_48118);
      sub_1EBDA(word_CBB10[0], word_48178[6 * (unsigned __int8)byte_CBB95], SHIWORD(dword_CBB1A), &unk_4811B);
      sub_1EBDA(word_CBB10[0], word_4817A[6 * (unsigned __int8)byte_CBB95], dword_CBB1E, &unk_4811E);
      switch ( (unsigned __int8)dword_CB909 )
      {
        case 9u:
        case 0xCu:
          sub_1EBDA(
            word_CBB10[0],
            word_48178[6 * (unsigned __int8)byte_CBB95],
            HIWORD(dword_CBB1A) + HIWORD(dword_CBB1E),
            &unk_48121);
          break;
        case 0xAu:
          sub_1EBDA(
            word_CBB10[0],
            word_4817A[6 * (unsigned __int8)byte_CBB95],
            dword_CBB1E + HIWORD(dword_CBB1E),
            &unk_48121);
          break;
        case 0xBu:
          sub_1EBDA(
            word_CBB10[0],
            word_48176[6 * (unsigned __int8)byte_CBB95],
            dword_CBB1A + HIWORD(dword_CBB1E),
            &unk_48121);
          break;
        default:
          break;
      }
      return sub_1F243(12, &unk_48118);
    case 1u:
      sub_1F064(word_CBB12, 0, dword_CBB1A, &unk_48108);
      sub_1F064(word_CBB12, byte_48161[(unsigned __int8)byte_CBB94], SHIWORD(dword_CBB1A), &unk_4810C);
      sub_1F064(word_CBB12, byte_48162[(unsigned __int8)byte_CBB94], dword_CBB1E, &unk_48110);
      switch ( (unsigned __int8)dword_CB909 )
      {
        case 9u:
        case 0xCu:
          v2 = HIWORD(dword_CBB1A);
          break;
        case 0xAu:
          v2 = dword_CBB1E;
          break;
        case 0xBu:
          v2 = dword_CBB1A;
          break;
        default:
          goto LABEL_20;
      }
      sub_1F064(word_CBB12, byte_48163[(unsigned __int8)byte_CBB94], v2 + HIWORD(dword_CBB1E), &unk_48114);
LABEL_20:
      sub_1F27F(2, &unk_4810A);
      sub_1F27F(2, &unk_4810E);
      sub_1F27F(2, &unk_48112);
      sub_1F27F(2, &unk_48116);
      sub_1F0F9(
        (unsigned __int16)dword_CBB26,
        word_CBB12,
        (unsigned __int16)word_4BE20[(unsigned __int8)dword_CB909],
        12,
        ",+*);:98HGFETSRQ",
        &unk_48124);
      return sub_1F27F(1, &unk_4812B);
    case 2u:
    case 0xAu:
      v3 = dword_CBAB2 + sub_1EE5C(word_4BC20[(unsigned __int16)word_CBB14]);
      v9 = word_4BC20[(unsigned __int16)word_CBB24];
      word_CBB0E = v3;
      word_CBAA0 = v3 + sub_1EE5C(v9);
      return sub_1F27F(2, &unk_4812D);
    case 3u:
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(1),
               COERCE_FLOAT(byte_CBB16),
               COERCE_FLOAT(64),
               0.0,
               (int)&unk_48100);
    case 4u:
      return sub_1F3C6(COERCE_FLOAT(1), 0.0, COERCE_FLOAT(byte_CBB18), COERCE_FLOAT(64), 0.0, (int)&unk_48104);
    case 5u:
      sub_1EBDA(word_CBB10[0], word_48176[6 * (unsigned __int8)byte_CBB95], dword_CBB1A, &unk_48118);
      sub_1F064(word_CBB12, 0, dword_CBB1A, &unk_48108);
      sub_1F27F(3, &unk_48109);
      result = sub_1F243(3, &unk_48118);
      if ( (_BYTE)dword_CB909 == 11 )
      {
        sub_1EBDA(
          word_CBB10[0],
          word_48176[6 * (unsigned __int8)byte_CBB95],
          dword_CBB1A + HIWORD(dword_CBB1E),
          &unk_48121);
        v5 = dword_CBB1A;
        goto LABEL_30;
      }
      return result;
    case 6u:
      sub_1EBDA(word_CBB10[0], word_48178[6 * (unsigned __int8)byte_CBB95], SHIWORD(dword_CBB1A), &unk_4811B);
      sub_1F064(word_CBB12, byte_48161[(unsigned __int8)byte_CBB94], SHIWORD(dword_CBB1A), &unk_4810C);
      sub_1F27F(3, &unk_4810D);
      result = sub_1F243(3, &unk_4811B);
      if ( (_BYTE)dword_CB909 == 9 )
      {
        sub_1EBDA(
          word_CBB10[0],
          word_48178[6 * (unsigned __int8)byte_CBB95],
          HIWORD(dword_CBB1A) + HIWORD(dword_CBB1E),
          &unk_48121);
        sub_1F064(
          word_CBB12,
          byte_48163[(unsigned __int8)byte_CBB94],
          HIWORD(dword_CBB1A) + HIWORD(dword_CBB1E),
          &unk_48114);
        sub_1F27F(3, &unk_48115);
        result = sub_1F243(3, &unk_48121);
      }
      if ( (_BYTE)dword_CB909 == 12 )
      {
        sub_1EBDA(
          word_CBB10[0],
          word_48178[6 * (unsigned __int8)byte_CBB95],
          HIWORD(dword_CBB1A) + HIWORD(dword_CBB1E),
          &unk_48121);
        sub_1F064(
          word_CBB12,
          byte_48163[(unsigned __int8)byte_CBB94],
          HIWORD(dword_CBB1A) + HIWORD(dword_CBB1E),
          &unk_48114);
        sub_1F27F(3, &unk_48115);
        goto LABEL_44;
      }
      return result;
    case 7u:
      sub_1EBDA(word_CBB10[0], word_4817A[6 * (unsigned __int8)byte_CBB95], dword_CBB1E, &unk_4811E);
      sub_1F064(word_CBB12, byte_48162[(unsigned __int8)byte_CBB94], dword_CBB1E, &unk_48110);
      sub_1F27F(3, &unk_48111);
      result = sub_1F243(3, &unk_4811E);
      if ( (_BYTE)dword_CB909 == 10 )
      {
        sub_1EBDA(
          word_CBB10[0],
          word_4817A[6 * (unsigned __int8)byte_CBB95],
          dword_CBB1E + HIWORD(dword_CBB1E),
          &unk_48121);
        v5 = dword_CBB1E;
LABEL_30:
        sub_1F064(word_CBB12, byte_48163[(unsigned __int8)byte_CBB94], v5 + HIWORD(dword_CBB1E), &unk_48114);
        sub_1F27F(3, &unk_48115);
        goto LABEL_44;
      }
      return result;
    case 8u:
      switch ( (unsigned __int8)dword_CB909 )
      {
        case 9u:
        case 0xCu:
          sub_1EBDA(
            word_CBB10[0],
            word_48178[6 * (unsigned __int8)byte_CBB95],
            HIWORD(dword_CBB1A) + HIWORD(dword_CBB1E),
            &unk_48121);
          v6 = HIWORD(dword_CBB1A);
          break;
        case 0xAu:
          sub_1EBDA(
            word_CBB10[0],
            word_4817A[6 * (unsigned __int8)byte_CBB95],
            dword_CBB1E + HIWORD(dword_CBB1E),
            &unk_48121);
          v6 = dword_CBB1E;
          break;
        case 0xBu:
          sub_1EBDA(
            word_CBB10[0],
            word_48176[6 * (unsigned __int8)byte_CBB95],
            dword_CBB1A + HIWORD(dword_CBB1E),
            &unk_48121);
          v6 = dword_CBB1A;
          break;
        default:
          goto LABEL_43;
      }
      sub_1F064(word_CBB12, byte_48163[(unsigned __int8)byte_CBB94], v6 + HIWORD(dword_CBB1E), &unk_48114);
LABEL_43:
      sub_1F27F(3, &unk_48115);
LABEL_44:
      result = sub_1F243(3, &unk_48121);
      break;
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
      v4 = HIWORD(dword_CBB26);
      word_CB950 = (*(__int16 *)((char *)&unk_4BB18 - v4 * 2) * (unsigned __int8)byte_4C488[(unsigned __int8)dword_CB909]) >> 8;
      word_CB946 = word_CB950;
      word_CB958 = word_4BA18[v4];
      word_CB956 = word_CB958;
      word_CB954 = word_CB958;
      word_CB952 = word_CB958;
      word_CB94E = word_CB958;
      word_CB94C = word_CB958;
      word_CB94A = word_CB958;
      word_CB948 = word_CB958;
      return sub_1F243(10, &unk_48130);
    case 0xEu:
      word_CB976 = sub_1EE34((unsigned __int16)word_CBB2C);
      return sub_1F243(1, &unk_4813A);
    case 0xFFu:
      v7 = byte_48150[dword_CB909 & 7];
      v8 = byte_48158[dword_CB909 & 7];
      byte_CBB93 = 1;
      byte_CBB95 = v7;
      byte_CBB94 = v8;
      sub_19A39(0);
      sub_19A39(1);
      sub_19A39(2);
      sub_19A39(3);
      sub_19A39(4);
      sub_19A39(11);
      sub_19A39(12);
      result = sub_19A39(14);
      byte_CBB93 = 0;
      break;
    default:
      return result;
  }
  return result;
}

