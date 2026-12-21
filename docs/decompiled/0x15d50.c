// sub_15D50 @ 0x15d50 size 0x27
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __userpurge sub_15D50(_BYTE *a1@<eax>, char a2)
{
  sub_15D1F(a1, 92, a2);
  sub_15D1F(a1 + 44, 1, 8 - a2);
}

