// sub_1731C @ 0x1731c size 0x84
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
signed int __stdcall sub_1731C(signed int *a1, int a2)
{
  signed int result; // eax
  unsigned int v3; // edi
  unsigned int v4; // esi

  if ( dword_573A0 != 0 )
  {
    *a1 = 512;
    return (signed int)a1;
  }
  else
  {
    v3 = dword_5741C + dword_57418;
    v4 = dword_57420 + dword_57424 + dword_5742C + dword_57428;
    result = 10 * dword_573A4 * (sub_27E8E(10) / (unsigned int)(10 * a2));
    if ( v3 != 0 )
    {
      if ( result <= v4 )
        result = 0;
      else
        result = (result - v4) / v3;
      if ( result < 1 )
        result = 1;
      *a1 = result;
    }
  }
  return result;
}

