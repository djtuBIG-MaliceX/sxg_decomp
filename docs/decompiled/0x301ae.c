// sub_301AE @ 0x301ae size 0x1d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_301AE(int a1, int a2)
{
  int v2; // eax

  v2 = sub_2FE98(a1, a2);
  if ( v2 != 0 )
    return *(_WORD *)(v2 + 40);
  else
    return 0;
}

