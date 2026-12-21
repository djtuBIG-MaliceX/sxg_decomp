// sub_14E2C @ 0x14e2c size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_14E2C@<eax>(__int16 a1@<fpstat>)
{
  __asm { fnclex }
  return a1;
}

