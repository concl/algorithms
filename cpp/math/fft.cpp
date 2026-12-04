/**
 * Author: concl
 * Status: Tested against random numpy data (need to implement convolution for more verification)
 * Tags: FFT, polynomial multiplication, convolution
 * 
 */

#include "math_base.hpp"
#include "../bit_tricks.hpp"
#include <bits/stdc++.h>

using namespace std;

using Complex = complex<double>;

vector<Complex> fft(const vector<Complex> &a, bool inverse=false) {
    if (a.size() <= 1) return a;
    
    vector<Complex> A = a;

    int n = a.size();
    int N = 1 << (log2_floor(n - 1) + 1);
    
    A.resize(N, Complex(0));

    vector<Complex> roots(N);
    for (int i = 0; i < N; i += 1) {
        double angle;
        if (inverse) {
            angle = -2 * PI * i / N;
        } else {
            angle = 2 * PI * i / N;
        }
        roots[i] = polar(1.0, angle);
    }

    for (int jump = N / 2; jump >= 1; jump >>= 1) {
        int fft_size = N / jump;
        vector<Complex> buff(fft_size);

        for (int start = 0; start < jump; start += 1) {
            
            int current_root = 0;
            for (int i = 0; i < fft_size / 2; i += 1) {
                Complex tw = roots[current_root] * A[start + 2 * i * jump + jump];
                buff[i] = A[start + 2 * i * jump] + tw;
                buff[i + fft_size / 2] = A[start + 2 * i * jump] - tw;
                current_root += jump;
            }
            
            for (int i = 0; i < fft_size; i += 1) A[start + i * jump] = buff[i];
        }
    }
    
    if (inverse) {
        for (int i = 0; i < N; i++) {
            A[i] /= N;
        }
    }

    return A;
}

vector<Complex> convolve(const vector<Complex> &a, const vector<Complex> &b) {
    
    int n = a.size();
    int m = b.size();
    
    vector<Complex> a_padded = a;
    vector<Complex> b_padded = b;
    a_padded.resize(n + m - 1, Complex(0));
    b_padded.resize(n + m - 1, Complex(0));
    
    vector<Complex> fft_a = fft(a_padded);
    vector<Complex> fft_b = fft(b_padded);
    
    vector<Complex> fft_c(fft_a.size());
    for (int i = 0; i < fft_a.size(); i++) {
        fft_c[i] = fft_a[i] * fft_b[i];
    }
    
    vector<Complex> res = fft(fft_c, true);
    res.resize(n + m - 1);
    return res;
}