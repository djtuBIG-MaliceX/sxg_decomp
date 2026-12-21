// sub_39169 @ 0x39169 size 0x18
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_39169()
{
  int v0; // eax

  v0 = dword_F4D10;
  if ( (unsigned __int16)dword_F4D0C > (unsigned __int16)dword_F4D10 )
    v0 = dword_F4D10 + 513;
  return v0 - dword_F4D0C;
}

