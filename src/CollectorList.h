#include <R.h>
#include <Rinternals.h>

class CollectorList {
  SEXP data_;
  R_xlen_t n_;

  // Rf_lengthgets() allocates and does not protect its argument,
  // so the old list must stay preserved until the new one is.
  void resize(R_xlen_t size) {
    SEXP old = data_;
    data_ = PROTECT(Rf_lengthgets(old, size));
    R_PreserveObject(data_);
    UNPROTECT(1);
    R_ReleaseObject(old);
  }

public:
  CollectorList(R_xlen_t size = 1) : n_(0) {
    data_ = Rf_allocVector(VECSXP, size);
    R_PreserveObject(data_);
  }

  void push_back(SEXP x) {
    if (Rf_xlength(data_) == n_) {
      resize(n_ * 2);
    }
    SET_VECTOR_ELT(data_, n_++, x);
  }

  operator SEXP() {
    if (Rf_xlength(data_) != n_) {
      resize(n_);
    }
    return data_;
  }

  ~CollectorList() { R_ReleaseObject(data_); }
};
