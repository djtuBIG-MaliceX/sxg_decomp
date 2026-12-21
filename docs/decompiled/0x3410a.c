// sub_3410A @ 0x3410a size 0x27
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_3410A()
{
  char *v0; // esi
  int i; // edi
  char v2; // bl
  int result; // eax

  v0 = (char *)&unk_CF2C0;
  for ( i = 64; i != 0; --i )
  {
    v2 = *v0;
    result = sub_33E24(0, (int)(v0 - 96));
    *v0 = v2;
    v0 += 288;
  }
  return result;
}

