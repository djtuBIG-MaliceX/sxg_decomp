// sub_3CD66 @ 0x3cd66 size 0x45
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3CD66(int a1)
{
  __int16 v1; // ax

  v1 = (BYTE1(dword_D3A64) & 0xF) + 16 * (dword_D3A64 & 0xF);
  if ( (unsigned __int16)v1 >= 0x1Cu )
  {
    if ( (unsigned __int16)((BYTE1(dword_D3A64) & 0xF) + 16 * (dword_D3A64 & 0xF)) > 0xE4u )
      v1 = 228;
  }
  else
  {
    v1 = 28;
  }
  return sub_3CA59(2 * (5 * v1 - 640));
}

