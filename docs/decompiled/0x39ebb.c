// sub_39EBB @ 0x39ebb size 0x24
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39EBB(unsigned __int16 a1, int a2)
{
  if ( a1 < 0x6000u )
    return dword_F34A0 + a1;
  else
    return *(_DWORD *)(a2 + 4 * a1 - 98048);
}

