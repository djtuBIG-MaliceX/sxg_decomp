// sub_38240 @ 0x38240 size 0x1bc
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __thiscall sub_38240(void *this, unsigned __int8 a2)
{
  __int16 result; // ax

  if ( a2 != 0 )
  {
    if ( a2 == 1 )
    {
      sub_381F0(word_F48A0, (unsigned __int8 *)&byte_CF196, 0xAu);
      sub_381F0(word_F48B4, byte_CF1A3, 6u);
      word_F48E6 = (unsigned __int8)byte_CF1A0;
      word_F48E4 = (unsigned __int8)byte_CF1A1;
      word_F48E8 = (unsigned __int8)byte_CF1A2;
      return (unsigned __int8)byte_CF1A2;
    }
    else if ( a2 == 2 )
    {
      sub_3820F(&word_F48C0, (unsigned __int8 *)&unk_CF1AB, (int)this, 0xAu);
      sub_381F0(word_F48D4, byte_CF1CA, 6u);
      word_F48EC = (unsigned __int8)byte_CF1BF;
      word_F48EA = (unsigned __int8)byte_CF1C0;
      word_F48EE = (unsigned __int8)byte_CF1C1;
      word_F48F0 = (unsigned __int8)byte_CF1C2;
      word_F48F2 = (unsigned __int8)byte_CF1C3;
      word_F4904 = word_F48D2;
      return word_F48D2;
    }
    else
    {
      result = a2 - 3;
      if ( a2 == 3 )
      {
        HIWORD(dword_F48E0) = (unsigned __int8)byte_CF18C;
        LOWORD(dword_F48E0) = (unsigned __int8)byte_CF18D;
        word_F48E6 = (unsigned __int8)byte_CF1A0;
        word_F48E4 = (unsigned __int8)byte_CF1A1;
        word_F48E8 = (unsigned __int8)byte_CF1A2;
        word_F48EC = (unsigned __int8)byte_CF1BF;
        word_F48EA = (unsigned __int8)byte_CF1C0;
        word_F48EE = (unsigned __int8)byte_CF1C1;
        word_F48F0 = (unsigned __int8)byte_CF1C2;
        word_F48F2 = (unsigned __int8)byte_CF1C3;
        return (unsigned __int8)byte_CF1C3;
      }
    }
  }
  else
  {
    sub_381F0(word_F4880, (unsigned __int8 *)byte_CF182, 0xAu);
    sub_381F0(&word_F4894, byte_CF18E, 6u);
    HIWORD(dword_F48E0) = (unsigned __int8)byte_CF18C;
    LOWORD(dword_F48E0) = (unsigned __int8)byte_CF18D;
    return (unsigned __int8)byte_CF18D;
  }
  return result;
}

