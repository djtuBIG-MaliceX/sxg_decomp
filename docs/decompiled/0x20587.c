// sub_20587 @ 0x20587 size 0x115
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_20587()
{
  int result; // eax

  dword_CBBA4 = 0;
  if ( dword_CBBA8 != 0 )
  {
    if ( BYTE1(dword_CBBAE) == 0 || byte_CBBAC == 0 )
      dword_CBBA4 = 1;
    if ( BYTE2(dword_CBBAE) == 0 || byte_CBBAD == 0 )
      dword_CBBA4 |= 2u;
    if ( HIBYTE(dword_CBBAE) == 0 || (_BYTE)dword_CBBAE == 0 )
      dword_CBBA4 |= 4u;
    if ( sub_28366(0) != 0 )
      dword_CBBA4 |= 0x10u;
    if ( sub_28366(1) != 0 )
      dword_CBBA4 |= 0x20u;
    if ( sub_28366(2) != 0 )
      dword_CBBA4 |= 0x40u;
    if ( sub_28366(3) != 0 || (dword_CBBA4 & 1) != 0 )
      LOBYTE(dword_CBBA4) = dword_CBBA4 | 0x80;
    if ( sub_28366(4) != 0 || (dword_CBBA4 & 1) != 0 )
      BYTE1(dword_CBBA4) |= 1u;
    result = sub_28366(5);
    if ( result != 0 || (dword_CBBA4 & 2) != 0 )
      BYTE1(dword_CBBA4) |= 2u;
  }
  else
  {
    if ( BYTE1(dword_CBBAE) == 0 || byte_CBBAC == 0 )
      dword_CBBA4 = 1;
    dword_CBBA4 |= 6u;
    result = sub_28366(0);
    if ( result != 0 )
      dword_CBBA4 |= 0x10u;
    LOWORD(dword_CBBA4) = dword_CBBA4 | 0x3E0;
  }
  return result;
}

