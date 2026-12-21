// sub_32293 @ 0x32293 size 0x34
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_32293(int a1, char a2)
{
  int result; // eax

  *(_BYTE *)(a1 + 106) = a2;
  sub_34D33(a1);
  sub_34BD0(a1);
  sub_348CC(a1);
  result = sub_34818(a1);
  if ( *(_BYTE *)(a1 + 7) > 1u )
    return sub_347BA(a1);
  return result;
}

