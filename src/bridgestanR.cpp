#include "bridgestanR.h"
#include "bridgestan.h"

void bs_model_construct_R(char** data, int* rng, bs_model** ptr_out,
                          bs_error** err_ptr) {
  *ptr_out = bs_model_construct(*data, *rng, err_ptr);
}

void bs_get_error_message_R(bs_error** err, char const** err_msg) {
  *err_msg = bs_get_error_message(*err);
}

void bs_get_error_type_R(bs_error** err, int* err_type) {
  *err_type = static_cast<int>(bs_get_error_type(*err));
}
void bs_free_error_R(bs_error** err_ptr) { bs_free_error(*err_ptr); }
void bs_version_R(int* major, int* minor, int* patch) {
  *major = bs_major_version;
  *minor = bs_minor_version;
  *patch = bs_patch_version;
}
void bs_model_destruct_R(bs_model** model) { bs_model_destruct(*model); }
void bs_name_R(bs_model** model, char const** name_out) {
  *name_out = bs_name(*model);
}
void bs_model_info_R(bs_model** model, char const** info_out) {
  *info_out = bs_model_info(*model);
}
void bs_param_names_R(bs_model** model, int* include_tp, int* include_gq,
                      char const** names_out) {
  *names_out = bs_param_names(*model, (*include_tp != 0), (*include_gq != 0));
}
void bs_param_unc_names_R(bs_model** model, char const** names_out) {
  *names_out = bs_param_unc_names(*model);
}
void bs_param_num_R(bs_model** model, int* include_tp, int* include_gq,
                    int* num_out) {
  *num_out = bs_param_num(*model, (*include_tp != 0), (*include_gq != 0));
}
void bs_param_unc_num_R(bs_model** model, int* num_out) {
  *num_out = bs_param_unc_num(*model);
}
void bs_param_constrain_R(bs_model** model, int* include_tp, int* include_gq,
                          const double* theta_unc, double* theta, bs_rng** rng,
                          int* return_code, bs_error** err_ptr) {
  *return_code
      = bs_param_constrain(*model, (*include_tp != 0), (*include_gq != 0),
                           theta_unc, theta, *rng, err_ptr);
}
void bs_param_unconstrain_R(bs_model** model, const double* theta,
                            double* theta_unc, int* return_code,
                            bs_error** err_ptr) {
  *return_code = bs_param_unconstrain(*model, theta, theta_unc, err_ptr);
}
void bs_param_unconstrain_json_R(bs_model** model, char const** json,
                                 double* theta_unc, int* return_code,
                                 bs_error** err_ptr) {
  *return_code = bs_param_unconstrain_json(*model, *json, theta_unc, err_ptr);
}
void bs_param_initialize_R(bs_model** model, char const** json, bs_rng** rng,
                           double* init_radius, int* max_tries, int* jacobian,
                           double* theta_unc, int* return_code,
                           bs_error** err_ptr) {
  *return_code
      = bs_param_initialize(*model, *json, *rng, *init_radius, *max_tries,
                            (*jacobian != 0), theta_unc, err_ptr);
}
void bs_log_density_R(bs_model** model, int* propto, int* jacobian,
                      const double* theta_unc, double* val, int* return_code,
                      bs_error** err_ptr) {
  *return_code = bs_log_density(*model, (*propto != 0), (*jacobian != 0),
                                theta_unc, val, err_ptr);
}
void bs_log_density_gradient_R(bs_model** model, int* propto, int* jacobian,
                               const double* theta_unc, double* val,
                               double* grad, int* return_code,
                               bs_error** err_ptr) {
  *return_code = bs_log_density_gradient(
      *model, (*propto != 0), (*jacobian != 0), theta_unc, val, grad, err_ptr);
}
void bs_log_density_hessian_R(bs_model** model, int* propto, int* jacobian,
                              const double* theta_unc, double* val,
                              double* grad, double* hess, int* return_code,
                              bs_error** err_ptr) {
  *return_code
      = bs_log_density_hessian(*model, (*propto != 0), (*jacobian != 0),
                               theta_unc, val, grad, hess, err_ptr);
}
void bs_log_density_hessian_vector_product_R(bs_model** model, int* propto,
                                             int* jacobian,
                                             const double* theta_unc,
                                             const double* vector, double* val,
                                             double* Hvp, int* return_code,
                                             bs_error** err_ptr) {
  *return_code = bs_log_density_hessian_vector_product(
      *model, (*propto != 0), (*jacobian != 0), theta_unc, vector, val, Hvp,
      err_ptr);
}
void bs_rng_construct_R(int* seed, bs_rng** ptr_out, bs_error** err_ptr) {
  *ptr_out = bs_rng_construct(*seed, err_ptr);
}
void bs_rng_destruct_R(bs_rng** rng) { bs_rng_destruct(*rng); }
