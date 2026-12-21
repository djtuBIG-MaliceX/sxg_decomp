// sub_3B92E @ 0x3b92e size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3B92E(int a1)
{
  if ( *(_BYTE *)(a1 + 313) == 1 && (word_D3A60 == 16 || (*(_BYTE *)(a1 + 304) & 0xF) == word_D3A60) )
    sub_3B8DA(a1);
  *(_DWORD *)(a1 + 284) = sub_34EBC;
}

