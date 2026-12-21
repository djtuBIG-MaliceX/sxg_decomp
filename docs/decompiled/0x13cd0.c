// _pow @ 0x13cd0 size 0x2
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
// attributes: thunk
double __cdecl pow(double X, double Y)
{
  _fload_withFB();
  return start(X, Y);
}

