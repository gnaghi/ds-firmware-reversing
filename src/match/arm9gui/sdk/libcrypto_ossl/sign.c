/* nioufw-flags: -opt speed */
/* nioufw-include-local: include */
/* nioufw: NitroCrypto additions of sign.o (no public source): the PKCS #1 DigestInfo parser used
   by the signature check (acsign) and the Montgomery exponentiation built on exponent strings.
   Reconstructed from the firmware (ARM9 GUI, sign.o of NitroCrypto libcrypto.thumb.a). */

#include <stddef.h>

/* ASN.1 tags of a PKCS #1 v1.5 DigestInfo */
#define ASN1_TAG_OCTET_STRING	0x04
#define ASN1_TAG_NULL		0x05
#define ASN1_TAG_OID		0x06
#define ASN1_TAG_SEQUENCE	0x30

/* Steps over the identifier and length octets of one DER element whose identifier must be 'tag';
   *data / *length are advanced past them, the content length is returned in *contentLength.
   Note: the long length form reads the same length octet for every byte and only steps over the
   first one when contentLength is given (the DigestInfo of a signature only uses short forms). */
int ASN1Skip(const unsigned char **data, unsigned long *length, int tag,
	     unsigned long *contentLength)
	{
	unsigned char lengthOctet;
	const unsigned char *p= *data;
	unsigned char numOctets;
	unsigned long len= *length;
	unsigned long value=0;

	if (*(p++) != tag) return(0);
	if (len < 1) return(0);
	len--;

	lengthOctet= *p;
	if (lengthOctet & 0x80)
		{
		numOctets=lengthOctet&0x7f;
		if (len < (unsigned long)numOctets+1) return(0);
		len-=numOctets;
		if (contentLength != NULL)
			{
			p++;
			do	{
				value=(value<<7)+(*p&0x7f);
				} while (--numOctets != 0);
			}
		else
			p+=numOctets;
		}
	else
		{
		value=lengthOctet;
		p++;
		if (len < 1) return(0);
		len--;
		}

	*data=p;
	*length=len;
	if (contentLength != NULL)
		*contentLength=value;
	return(1);
	}

/* Parses a DER DigestInfo (SEQUENCE { SEQUENCE { OID, NULL }, OCTET STRING }) and returns the
   algorithm OID and the digest (pointer into the input and length; each output is optional). */
int ParseSignHash(const unsigned char *data, unsigned long length,
		  const unsigned char **oid, unsigned long *oidLength,
		  const unsigned char **hash, unsigned long *hashLength)
	{
	unsigned long itemLength;

	if (!ASN1Skip(&data,&length,ASN1_TAG_SEQUENCE,NULL)) return(0);
	if (!ASN1Skip(&data,&length,ASN1_TAG_SEQUENCE,NULL)) return(0);

	if (!ASN1Skip(&data,&length,ASN1_TAG_OID,&itemLength)) return(0);
	if (oid != NULL) *oid=data;
	if (oidLength != NULL) *oidLength=itemLength;
	data+=itemLength;
	if (length < itemLength) return(0);
	length-=itemLength;

	if (!ASN1Skip(&data,&length,ASN1_TAG_NULL,&itemLength)) return(0);
	data+=itemLength;
	if (length < itemLength) return(0);
	length-=itemLength;

	if (!ASN1Skip(&data,&length,ASN1_TAG_OCTET_STRING,&itemLength)) return(0);
	if (hash != NULL) *hash=data;
	if (hashLength != NULL) *hashLength=itemLength;
	return(1);
	}
