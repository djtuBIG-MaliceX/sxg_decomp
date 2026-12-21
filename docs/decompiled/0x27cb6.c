// sub_27CB6 @ 0x27cb6 size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
LARGE_INTEGER sub_27CB6()
{
  union _LARGE_INTEGER CurrentTime; // [esp+0h] [ebp-Ch] BYREF
  ULONG Remainder; // [esp+8h] [ebp-4h] BYREF

  KeQuerySystemTime(&CurrentTime);
  return RtlExtendedLargeIntegerDivide(CurrentTime, 0x2710u, &Remainder);
}

