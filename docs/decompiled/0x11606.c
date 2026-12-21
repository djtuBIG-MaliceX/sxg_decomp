// sub_11606 @ 0x11606 size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_11606(int a1, unsigned int a2)
{
  __int64 v2; // rax

  if ( a1 == 0x80000000 )
    LODWORD(v2) = 0;
  else
    return (__int64)(pow(2.0, (double)a1 * 0.000000012715657552083334) * (double)a2);
  return v2;
}

