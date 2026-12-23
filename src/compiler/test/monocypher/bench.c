// each round feeds on the last one, so the final bytes check the whole run
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "monocypher.h"
#include "monocypher-ed25519.h"
#include "utils.h"

#define SIZE (1024 * 1024)

static u8  buf[SIZE];
static u64 work_area[SIZE / 8];
static u8  result[64];

static void aead(size_t rounds)
{
	u8 key[32], nonce[24];
	p_random(key, 32);
	p_random(nonce, 24);
	FOR (i, 0, rounds) {
		crypto_aead_lock(buf, result, key, nonce, 0, 0, buf, SIZE);
		memcpy(key, buf, 32);
	}
}

static void blake2b(size_t rounds)
{
	u8 key[32];
	p_random(key, 32);
	FOR (i, 0, rounds) {
		crypto_blake2b_keyed(result, 64, key, 32, buf, SIZE);
		memcpy(buf, result, 64);
	}
}

static void sha512(size_t rounds)
{
	FOR (i, 0, rounds) {
		crypto_sha512(result, buf, SIZE);
		memcpy(buf, result, 64);
	}
}

static void argon2i(size_t rounds)
{
	u8 pass[32], salt[16];
	p_random(pass, 32);
	p_random(salt, 16);
	crypto_argon2_config config = {CRYPTO_ARGON2_I, SIZE / 1024, 3, 1};
	crypto_argon2_inputs inputs = {pass, salt, 32, 16};
	FOR (i, 0, rounds) {
		crypto_argon2(result, 32, work_area, config, inputs, crypto_argon2_no_extras);
		memcpy(pass, result, 32);
	}
}

static void x25519(size_t rounds)
{
	u8 point[32] = {9};
	p_random(result, 32);
	FOR (i, 0, rounds) {
		crypto_x25519(result, result, point);
	}
}

static void eddsa(size_t rounds)
{
	u8 seed[32], sk[64], pk[32];
	p_random(seed, 32);
	p_random(result, 64);
	crypto_eddsa_key_pair(sk, pk, seed);
	FOR (i, 0, rounds) {
		u8 message[64];
		memcpy(message, result, 64);
		crypto_eddsa_sign(result, sk, message, 64);
		if (crypto_eddsa_check(result, pk, message, 64)) {
			exit(1);
		}
	}
}

static const struct {
	const char *name;
	void (*run)(size_t rounds);
	size_t rounds;
} workloads[] = {
	{"aead",    aead,    300},
	{"blake2b", blake2b, 250},
	{"sha512",  sha512,  330},
	{"argon2i", argon2i, 200},
	{"x25519",  x25519,  9000},
	{"eddsa",   eddsa,   4800},
};

int main(int argc, char *argv[])
{
	p_random(buf, SIZE);
	FOR (w, 0, sizeof(workloads) / sizeof(workloads[0])) {
		if (strcmp(argv[1], workloads[w].name) == 0) {
			clock_t start = clock();
			workloads[w].run(workloads[w].rounds);
			clock_t end = clock();
			FOR (i, 0, 16) {
				printf("%02x", result[i]);
			}
			printf("\nseconds: %.3f\n", (double)(end - start) / CLOCKS_PER_SEC);
		}
	}
}
