// sub_1E07C @ 0x1e07c size 0x181
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1E07C(unsigned __int8 a1)
{
  int result; // eax

  if ( a1 != 0 )
  {
    switch ( a1 )
    {
      case 1u:
        word_CBA5A = ((125 * (*(int *)((char *)&dword_CBB50 + 2) - 64)) >> 5) & 0x3FF;
        word_CBA5C = word_CBA5A;
        return sub_1F243(2, &unk_48675);
      case 2u:
        return sub_1F3C6(
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(1),
                 COERCE_FLOAT((unsigned __int8)word_CBB54),
                 COERCE_FLOAT(64),
                 0.0,
                 (int)&unk_48650);
      case 3u:
        return sub_1F3C6(
                 COERCE_FLOAT(1),
                 0.0,
                 COERCE_FLOAT((unsigned __int8)word_CBB56),
                 COERCE_FLOAT(64),
                 0.0,
                 (int)&unk_48654);
      case 9u:
        return sub_1E027(dword_CBB62);
      case 0xAu:
        sub_1F0F9(HIWORD(dword_CBB62), 10, 1, 0, &unk_48688, &unk_48680);
        return sub_1F243(16, &unk_48688);
      default:
        result = a1 - 255;
        if ( a1 == 255 )
        {
          byte_CBB93 = 1;
          sub_1E07C(0);
          sub_1E07C(1);
          sub_1E07C(2);
          sub_1E07C(3);
          sub_1E07C(9);
          result = sub_1E07C(10);
          if ( word_CBB82 == 1 )
          {
            word_CB9EC = 362;
            word_CB9EA = 362;
          }
          else
          {
            word_CB9EC = 181;
            word_CB9EA = 181;
          }
          byte_CBB93 = 0;
        }
        break;
    }
  }
  else
  {
    word_CBAEE = HIWORD(dword_CBB0A) + sub_1EE5C(word_4BD20[(unsigned __int16)dword_CBB50]);
    word_CBAE6 = word_CBAEE;
    word_CBAF8 = word_CBAEE;
    return sub_1F27F(3, &unk_48665);
  }
  return result;
}

