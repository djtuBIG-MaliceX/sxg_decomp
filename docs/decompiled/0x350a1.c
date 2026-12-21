// sub_350A1 @ 0x350a1 size 0x26
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_350A1(_BYTE *a1)
{
  int result; // eax

  if ( a1[305] == 18 )
  {
    a1[311] -= 18;
    result = sub_3B168(a1);
    a1[323] = 0;
  }
  return result;
}

