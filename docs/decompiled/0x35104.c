// sub_35104 @ 0x35104 size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_35104(int a1)
{
  int result; // eax
  unsigned __int8 v2; // cl

  result = a1;
  v2 = *(_BYTE *)(a1 + 313);
  if ( (unsigned __int16)word_D3A60 >= 0x10u || v2 == word_D3A60 )
  {
    *(_BYTE *)(a1 + 304) = v2;
    *(_DWORD *)(a1 + 284) = sub_350C7;
  }
  else
  {
    *(_DWORD *)(a1 + 284) = sub_34EBC;
  }
  return result;
}

