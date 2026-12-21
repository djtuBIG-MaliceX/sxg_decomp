// sub_259AC @ 0x259ac size 0x63
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_259AC(int a1, int a2)
{
  int result; // eax

  result = sub_2578E(a1, a2);
  if ( result != 1 && byte_CB908 == 0 )
  {
    result = BYTE2(dword_CB909);
    if ( BYTE2(dword_CB909) <= 0x11u )
    {
      if ( BYTE2(dword_CB909) < 0xAu && BYTE2(dword_CB909) != 1 )
      {
        if ( BYTE2(dword_CB909) <= 1u || BYTE2(dword_CB909) > 9u )
          return result;
        return sub_25844(a1, a2);
      }
      return sub_258F8(a1, a2);
    }
    if ( BYTE2(dword_CB909) == 19 )
      return sub_258F8(a1, a2);
    if ( BYTE2(dword_CB909) > 0x13u && BYTE2(dword_CB909) <= 0x16u )
      return sub_25844(a1, a2);
  }
  return result;
}

