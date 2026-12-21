// sub_12230 @ 0x12230 size 0x34
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
PVOID __cdecl sub_12230(SIZE_T NumberOfBytes)
{
  PVOID PoolWithTag; // edx

  PoolWithTag = ExAllocatePoolWithTag(PagedPool, NumberOfBytes, 0x79536D44u);
  if ( PoolWithTag != nullptr )
    memset(PoolWithTag, 0, NumberOfBytes);
  return PoolWithTag;
}

