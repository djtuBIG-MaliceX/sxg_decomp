// sub_383FC @ 0x383fc size 0x32b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __stdcall sub_383FC(int a1)
{
  unsigned __int8 result; // al
  char v2; // si
  int v3; // ecx
  unsigned __int8 v4; // al
  int v5; // ecx
  int v6; // [esp-4h] [ebp-8h]

  result = a1;
  if ( (unsigned __int8)a1 <= 0x13u )
  {
    if ( (unsigned __int8)a1 > 0xCu )
    {
      if ( (unsigned __int8)a1 != 13 )
      {
        if ( (unsigned __int8)a1 > 0xDu && (unsigned __int8)a1 <= 0x13u )
        {
          LOBYTE(a1) = a1 - 4;
          word_F4880[(unsigned __int8)a1] = (unsigned __int8)byte_CF180[result];
          return sub_3F0AC(0, a1);
        }
        return result;
      }
      LOWORD(dword_F48E0) = (unsigned __int8)byte_CF18D;
      v6 = 0;
    }
    else
    {
      if ( (unsigned __int8)a1 != 12 )
      {
        v2 = 0;
        if ( (unsigned __int8)a1 <= 1u )
        {
          sub_3F075(0, 1);
          sub_37F66(0);
          nullsub_8();
          sub_3F0AC(0, 255);
          sub_32DF3();
          nullsub_8();
          sub_3F37D(0);
          sub_32ECD();
          return sub_3F075(v2, 0);
        }
        else if ( (unsigned __int8)a1 <= 0xBu )
        {
          LOBYTE(a1) = a1 - 2;
          word_F4880[(unsigned __int8)a1] = (unsigned __int8)byte_CF180[result];
          return sub_3F0AC(0, a1);
        }
        return result;
      }
      HIWORD(dword_F48E0) = (unsigned __int8)byte_CF18C;
      v6 = 1;
    }
    return sub_3F0AC(3, v6);
  }
  if ( (unsigned __int8)a1 <= 0x28u )
  {
    v3 = (unsigned __int8)a1;
    if ( (unsigned __int8)a1 > 0x21u )
    {
      if ( (unsigned __int8)a1 == 34 )
      {
        word_F48E8 = (unsigned __int8)byte_CF1A2;
        v6 = 4;
        return sub_3F0AC(3, v6);
      }
      if ( (unsigned __int8)a1 <= 0x22u || (unsigned __int8)a1 > 0x28u )
        return result;
      v4 = a1 - 25;
    }
    else
    {
      if ( (unsigned __int8)a1 == 33 )
      {
        word_F48E4 = (unsigned __int8)byte_CF1A1;
        v6 = 2;
        return sub_3F0AC(3, v6);
      }
      if ( (unsigned __int8)a1 < 0x14u )
        return result;
      if ( (unsigned __int8)a1 <= 0x15u )
      {
        sub_3F075(1, 1);
        sub_37F66(1);
        nullsub_8();
        sub_3F0AC(1, 255);
        sub_32E67();
        nullsub_8();
        sub_3F37D(1);
        sub_32F0D();
        return sub_3F075(1, 0);
      }
      if ( (unsigned __int8)a1 > 0x1Fu )
      {
        if ( (unsigned __int8)a1 != 32 )
          return result;
        word_F48E6 = (unsigned __int8)byte_CF1A0;
        v6 = 3;
        return sub_3F0AC(3, v6);
      }
      v4 = a1 - 22;
    }
    LOBYTE(a1) = v4;
    word_F48A0[v4] = (unsigned __int8)byte_CF180[v3];
    return sub_3F0AC(1, a1);
  }
  v5 = (unsigned __int8)a1;
  switch ( (char)a1 )
  {
    case ')':
    case '*':
      v2 = 2;
      sub_3F075(2, 1);
      sub_37F66(2);
      nullsub_8();
      sub_3F0AC(2, 255);
      sub_32EB4();
      nullsub_8();
      sub_3F37D(2);
      sub_32F35();
      return sub_3F075(v2, 0);
    case '+':
    case '-':
    case '/':
    case '1':
    case '3':
    case '5':
    case '7':
    case '9':
    case ';':
      LOBYTE(a1) = ((unsigned __int8)a1 - 43) / 2;
      sub_3820F(&word_F48C0[(unsigned __int8)a1], (unsigned __int8 *)&byte_CF180[v5], v5, 1u);
      goto LABEL_45;
    case '=':
      sub_3820F(&word_F48D2, (unsigned __int8 *)&unk_CF1BD, (unsigned __int8)a1, 1u);
      result = word_F48D2;
      word_F4904 = word_F48D2;
      if ( byte_CF1C3 == 0 )
        return sub_3F0AC(2, 9);
      return result;
    case '?':
      word_F48EC = (unsigned __int8)byte_CF1BF;
      v6 = 6;
      return sub_3F0AC(3, v6);
    case '@':
      word_F48EA = (unsigned __int8)byte_CF1C0;
      v6 = 5;
      return sub_3F0AC(3, v6);
    case 'A':
      word_F48EE = (unsigned __int8)byte_CF1C1;
      v6 = 7;
      return sub_3F0AC(3, v6);
    case 'B':
      word_F48F0 = (unsigned __int8)byte_CF1C2;
      v6 = 8;
      return sub_3F0AC(3, v6);
    case 'C':
      word_F48F2 = (unsigned __int8)byte_CF1C3;
      sub_37F66(2);
      v6 = 9;
      return sub_3F0AC(3, v6);
    case 'D':
      return sub_39036();
    case 'J':
    case 'K':
    case 'L':
    case 'M':
    case 'N':
    case 'O':
      LOBYTE(a1) = a1 - 64;
      word_F48C0[(unsigned __int8)a1] = (unsigned __int8)byte_CF180[result];
LABEL_45:
      result = sub_3F0AC(2, a1);
      break;
    default:
      return result;
  }
  return result;
}

