// sub_11DA0 @ 0x11da0 size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int *__thiscall sub_11DA0(int **this)
{
  int *v2; // ecx
  int *result; // eax

  while ( *(this + 1) != nullptr )
  {
    v2 = *(this + 1);
    if ( v2 != nullptr )
    {
      *(this + 1) = (int *)*v2;
      *v2 = 0;
      result = ULI::`scalar deleting destructor'(v2, 1);
    }
  }
  return result;
}

