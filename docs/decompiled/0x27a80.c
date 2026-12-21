// sub_27A80 @ 0x27a80 size 0xd4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_27A80(unsigned int a1, unsigned int a2)
{
  int v2; // edi
  int v3; // ecx
  int v4; // esi
  int result; // eax
  int v6; // edx

  v2 = sub_25A0F(a2, a1);
  v4 = sub_25BCC(v3, a1);
  result = sub_26136(a1, a2);
  if ( v2 != 0 || v4 != 0 || result != 0 )
    return result;
  if ( byte_CB908 == 0 )
  {
    result = BYTE2(dword_CB909);
    if ( BYTE2(dword_CB909) > 0x11u )
    {
      if ( BYTE2(dword_CB909) != 19 )
      {
        if ( BYTE2(dword_CB909) <= 0x13u || BYTE2(dword_CB909) > 0x16u )
          return result;
        return sub_263F6(a2, v6, a1);
      }
    }
    else if ( BYTE2(dword_CB909) < 0xAu && BYTE2(dword_CB909) != 1 )
    {
      if ( BYTE2(dword_CB909) <= 1u || BYTE2(dword_CB909) > 9u )
        return result;
      return sub_263F6(a2, v6, a1);
    }
    return sub_27253(a2, v6, a1);
  }
  if ( byte_CB908 == 2 )
  {
    result = BYTE2(dword_CB909);
    if ( BYTE2(dword_CB909) >= 5u && BYTE2(dword_CB909) <= 8u )
      return sub_2677A(a2, v6, a1);
  }
  else
  {
    result = (unsigned __int8)byte_CB908 - 3;
    if ( byte_CB908 == 3 )
    {
      result = BYTE2(dword_CB909);
      if ( BYTE2(dword_CB909) != 0
        && (BYTE2(dword_CB909) <= 8u || BYTE2(dword_CB909) > 9u && BYTE2(dword_CB909) <= 0xCu) )
      {
        return sub_26CD8(a2, a1);
      }
    }
  }
  return result;
}

