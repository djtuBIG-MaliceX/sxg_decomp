// sub_31870 @ 0x31870 size 0x4a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_31870(unsigned __int16 a1, int a2)
{
  unsigned __int16 v2; // ax
  int v3; // ecx
  unsigned __int16 v4; // ax
  int v5; // edx
  __int16 result; // ax

  v2 = word_EB784;
  if ( (unsigned __int16)word_EB784 < 0xF9Fu )
  {
    v3 = dword_EB780;
  }
  else
  {
    sub_31844();
    v3 = dword_EB780;
    *(_DWORD *)dword_EB780 = 0;
    v2 = 1;
  }
  *(_DWORD *)(v3 + 4 * v2) = a1;
  v4 = v2 + 1;
  v5 = v4;
  result = v4 + 1;
  *(_DWORD *)(v3 + 4 * v5) = a2;
  word_EB784 = result;
  return result;
}

