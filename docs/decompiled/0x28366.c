// sub_28366 @ 0x28366 size 0xa6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_28366(char a1)
{
  bool v1; // zf

  if ( a1 != 0 )
  {
    switch ( a1 )
    {
      case 1:
        if ( word_CEB86 != 0 )
          return false;
        v1 = word_CEB74 == 0;
        break;
      case 2:
        if ( word_CEB88 != 0 )
          return false;
        v1 = word_CEB76 == 0;
        break;
      case 3:
        if ( word_CEB7C != 0 )
          return false;
        v1 = word_CEB7E == 0;
        break;
      case 4:
        if ( word_CEB80 != 0 )
          return false;
        v1 = word_CEB82 == 0;
        break;
      default:
        if ( a1 != 5 || word_CEB5E != 0 )
          return false;
        v1 = word_CEB64 == 0;
        break;
    }
  }
  else
  {
    if ( word_CEBE8 != 0 || word_CEBE6 != 0 || word_CEC00 != 0 )
      return false;
    return word_CEBFE == 0;
  }
  return v1;
}

