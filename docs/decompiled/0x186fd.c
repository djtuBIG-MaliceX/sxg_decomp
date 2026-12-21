// sub_186FD @ 0x186fd size 0x6f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_186FD()
{
  unsigned int v0; // eax

  v0 = 254;
  __outbyte(0x22u, 0xFEu);
  LOBYTE(v0) = __inbyte(0x23u);
  if ( v0 >= 0x50 )
  {
    dword_C5598 = 773;
    dword_C55B4 = 1;
LABEL_7:
    dword_C55A8 = 5;
    return v0;
  }
  if ( v0 >= 0x30 || v0 == 33 )
  {
    dword_C55B4 = 0;
    dword_C5598 = 517;
    goto LABEL_7;
  }
  dword_C55B4 = 0;
  dword_C5598 = 4;
  dword_C55A8 = 4;
  LOBYTE(v0) = 4;
  return v0;
}

