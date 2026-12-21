// sub_3D8F9 @ 0x3d8f9 size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_3D8F9@<eax>(_BYTE *a1@<esi>)
{
  unsigned __int8 v1; // al
  int result; // eax

  v1 = a1[307] & 0xF;
  a1[320] = v1;
  result = sub_3431F((int)&byte_CF260[288 * v1]);
  a1[326] |= 1u;
  return result;
}

