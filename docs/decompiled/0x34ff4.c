// sub_34FF4 @ 0x34ff4 size 0x48
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34FF4(int a1)
{
  int result; // eax

  result = a1;
  if ( (unsigned __int16)word_D3A60 >= 0x10u || (*(_BYTE *)(a1 + 313) & 0xF) == word_D3A60 )
  {
    *(_BYTE *)(a1 + 304) = *(_BYTE *)(a1 + 313);
    *(_DWORD *)(a1 + 284) = sub_34FBE;
  }
  else
  {
    *(_DWORD *)(a1 + 284) = sub_34EBC;
  }
  return result;
}

