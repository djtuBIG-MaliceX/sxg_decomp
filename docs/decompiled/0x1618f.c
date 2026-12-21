// sub_1618F @ 0x1618f size 0x91
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1618F(int a1, int a2)
{
  __int16 v2; // dx
  int result; // eax

  if ( a2 != 0 )
  {
    v2 = sub_1876C();
    result = 1;
    dword_57394 = (v2 & 0x200) == 0;
    dword_57398 = (unsigned __int8)v2;
    if ( (unsigned __int8)v2 >= 5u )
    {
      if ( (v2 & 0x100) != 0 )
      {
        dword_57238 = 2;
        dword_5739C = 1;
      }
      else
      {
        dword_5739C = 0;
        dword_57238 = 1;
      }
      return result;
    }
    return 0;
  }
  if ( a1 == 1 )
  {
    if ( (unsigned int)dword_57398 >= 5 )
    {
      dword_57238 = 1;
      return 1;
    }
    return 0;
  }
  if ( a1 != 2 )
    return 0;
  result = 0;
  if ( dword_5739C != 0 )
  {
    dword_57238 = 2;
    return 1;
  }
  return result;
}

