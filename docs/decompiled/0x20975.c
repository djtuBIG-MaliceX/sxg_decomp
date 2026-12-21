// sub_20975 @ 0x20975 size 0x37e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_20975(unsigned __int8 a1)
{
  int result; // eax

  result = a1;
  if ( a1 != 0 )
  {
    result = a1 - 1;
    if ( a1 == 1 )
    {
      flt_CBFFC = 0.0;
      flt_CBFF8 = 0.0;
      flt_CBFF4 = 0.0;
      *(float *)&dword_CBFF0 = 0.0;
      *(float *)&dword_CBFEC = 0.0;
      flt_CBFE8 = 0.0;
      flt_CBFE4 = 0.0;
      flt_CBFE0 = 0.0;
      flt_CBFDC = 0.0;
    }
    else
    {
      result = a1 - 2;
      if ( a1 != 2 )
      {
        result = a1 - 3;
        if ( a1 == 3 )
        {
LABEL_8:
          flt_CC058 = 0.0;
          flt_CC068 = 0.0;
          flt_CC064 = 0.0;
          flt_CC060 = 0.0;
          flt_CC05C = 0.0;
          return result;
        }
        result = a1 - 15;
        if ( a1 != 15 )
        {
          result = a1 - 255;
          if ( a1 != 255 )
            return result;
          flt_CBFD8 = 0.0;
          flt_CBFD4 = 0.0;
          flt_CBFD0 = 0.0;
          flt_CBFCC = 0.0;
          *(float *)&dword_CBFC8 = 0.0;
          *(float *)&dword_CBFC4 = 0.0;
          flt_CBFC0 = 0.0;
          flt_CBFBC = 0.0;
          flt_CBFB8 = 0.0;
          flt_CBFFC = 0.0;
          flt_CBFF8 = 0.0;
          flt_CBFF4 = 0.0;
          *(float *)&dword_CBFF0 = 0.0;
          *(float *)&dword_CBFEC = 0.0;
          flt_CBFE8 = 0.0;
          flt_CBFE4 = 0.0;
          flt_CBFE0 = 0.0;
          flt_CBFDC = 0.0;
          flt_CC054 = 0.0;
          *(float *)&dword_CC050 = 0.0;
          *(float *)&dword_CC04C = 0.0;
          flt_CC048 = 0.0;
          flt_CC044 = 0.0;
          flt_CC040 = 0.0;
          flt_CC03C = 0.0;
          flt_CC038 = 0.0;
          flt_CC034 = 0.0;
          flt_CC030 = 0.0;
          flt_CC02C = 0.0;
          flt_CC028 = 0.0;
          flt_CC024 = 0.0;
          flt_CC020 = 0.0;
          flt_CC01C = 0.0;
          flt_CC018 = 0.0;
          flt_CC014 = 0.0;
          flt_CC010 = 0.0;
          flt_CC00C = 0.0;
          flt_CC008 = 0.0;
          flt_CC004 = 0.0;
          flt_CC000 = 0.0;
          goto LABEL_8;
        }
        flt_CBFD8 = 0.0;
        flt_CBFD4 = 0.0;
        flt_CBFD0 = 0.0;
        flt_CBFCC = 0.0;
        *(float *)&dword_CBFC8 = 0.0;
        *(float *)&dword_CBFC4 = 0.0;
        flt_CBFC0 = 0.0;
        flt_CBFBC = 0.0;
        flt_CBFB8 = 0.0;
        flt_CBFFC = 0.0;
        flt_CBFF8 = 0.0;
        flt_CBFF4 = 0.0;
        *(float *)&dword_CBFF0 = 0.0;
        *(float *)&dword_CBFEC = 0.0;
        flt_CBFE8 = 0.0;
        flt_CBFE4 = 0.0;
        flt_CBFE0 = 0.0;
        flt_CBFDC = 0.0;
      }
      flt_CC054 = 0.0;
      *(float *)&dword_CC050 = 0.0;
      *(float *)&dword_CC04C = 0.0;
      flt_CC048 = 0.0;
      flt_CC044 = 0.0;
      flt_CC040 = 0.0;
      flt_CC03C = 0.0;
      flt_CC038 = 0.0;
      flt_CC034 = 0.0;
      flt_CC030 = 0.0;
      flt_CC02C = 0.0;
      flt_CC028 = 0.0;
      flt_CC024 = 0.0;
      flt_CC020 = 0.0;
      flt_CC01C = 0.0;
      flt_CC018 = 0.0;
      flt_CC014 = 0.0;
      flt_CC010 = 0.0;
      flt_CC00C = 0.0;
      flt_CC008 = 0.0;
      flt_CC004 = 0.0;
      flt_CC000 = 0.0;
    }
  }
  else
  {
    flt_CBFD8 = 0.0;
    flt_CBFD4 = 0.0;
    flt_CBFD0 = 0.0;
    flt_CBFCC = 0.0;
    *(float *)&dword_CBFC8 = 0.0;
    *(float *)&dword_CBFC4 = 0.0;
    flt_CBFC0 = 0.0;
    flt_CBFBC = 0.0;
    flt_CBFB8 = 0.0;
  }
  return result;
}

