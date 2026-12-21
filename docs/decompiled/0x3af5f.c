// sub_3AF5F @ 0x3af5f size 0x7c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3AF5F(char a1, char a2, unsigned __int8 a3)
{
  unsigned __int16 v3; // ax
  int v4; // eax
  int v6; // eax

  HIBYTE(v3) = a1;
  LOBYTE(v3) = a2;
  v4 = sub_31B1C(a3 | (v3 << 8));
  if ( v4 != 0 )
    return *(_WORD *)(v4 + 776) + 51;
  if ( byte_CF1E0 == 0 || byte_CF1E0 != 1 )
  {
    v6 = dword_F348C;
    return *(unsigned __int8 *)(a3 + v6);
  }
  switch ( a1 )
  {
    case 'x':
      v6 = dword_F3498;
      return *(unsigned __int8 *)(a3 + v6);
    case '~':
      if ( a2 != 0 )
        return 20;
      v6 = dword_F3494;
      return *(unsigned __int8 *)(a3 + v6);
    default:
      v6 = dword_F3490;
      return *(unsigned __int8 *)(a3 + v6);
  }
}

