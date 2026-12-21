// sub_3F37D @ 0x3f37d size 0xbe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F37D(unsigned __int8 a1)
{
  int result; // eax
  unsigned __int8 j; // [esp+Ch] [ebp+8h]
  unsigned __int8 i; // [esp+Ch] [ebp+8h]
  unsigned __int8 k; // [esp+Ch] [ebp+8h]

  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      sub_31A11((_BYTE *)0xB, (unsigned __int8)byte_F467A << 16);
      for ( i = 0; i < 0x10u; ++i )
        result = sub_3F0AC(1u, i);
    }
    else if ( a1 == 2 )
    {
      sub_3F090();
      sub_31A11((_BYTE *)0xC, (unsigned __int8)byte_F467B + ((unsigned __int8)byte_F4678 << 8));
      for ( j = 0; j < 0x10u; ++j )
        result = sub_3F0AC(2u, j);
    }
    else
    {
      result = a1 - 3;
      if ( a1 == 3 )
        return sub_3F039(0x17u, byte_51644);
    }
  }
  else
  {
    sub_31A11((_BYTE *)0xA, (unsigned __int8)byte_F4679 << 24);
    for ( k = 0; k < 0x10u; ++k )
      result = sub_3F0AC(0, k);
  }
  return result;
}

