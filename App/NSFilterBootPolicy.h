#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, NSFilterBootPolicyError) {
    NSFilterBootPolicyUnsupported = 1,
    NSFilterBootPolicyReadbackFailed,
    NSFilterBootPolicyCopyFailed,
    NSFilterBootPolicyPersistenceFailed,
    NSFilterBootPolicyMigrationLatchFailed,
};

// Every candidate requires the actual policy; runtime support, readback,
// copy retention and persistence are checked separately.
FOUNDATION_EXPORT BOOL NSFilterBootPolicyRead(id configuration, BOOL *value, NSError **error);
FOUNDATION_EXPORT BOOL NSFilterBootPolicyApply(id configuration, NSError **error);
// A missing private selector is an unsupported capability, not a
// verified fallback. Candidates may still be saved, but their fallback stays
// unknown and must be shown as such to the user.
FOUNDATION_EXPORT BOOL NSFilterBootPolicyUnavailable(id configuration);
FOUNDATION_EXPORT BOOL NSFilterBootPolicyApplyWhenAvailable(id configuration, NSError **error);
FOUNDATION_EXPORT NSDictionary *NSFilterBootPolicyReport(id configuration);
FOUNDATION_EXPORT NSString *NSFilterBootPolicyStatus(id configuration, BOOL loaded);

// Capture public scope and the complete vendor metadata independently of copies.
// The private flag is read separately; it is never stored in vendorConfiguration.
FOUNDATION_EXPORT NSDictionary *NSFilterConfigurationFields(id configuration);
// Receipts are per-save bookkeeping. Match all other fields for restart ownership.
FOUNDATION_EXPORT NSDictionary *NSFilterConfigurationWithoutSaveReceipt(NSDictionary *fields);
FOUNDATION_EXPORT BOOL NSFilterConfigurationValidate(id configuration, NSDictionary *expectedFields,
                                                     BOOL requireBootPolicy, NSError **error);
FOUNDATION_EXPORT id NSFilterConfigurationCheckedCopy(id configuration, BOOL requireBootPolicy,
                                                      NSError **error);

// Record completed migrations only after a transaction succeeds. Failed or
// interrupted work remains retryable because it is never durably recorded.
FOUNDATION_EXPORT BOOL NSFilterBootPolicyClaimMigration(NSUserDefaults *defaults, NSString *target,
                                                        NSError **error);
FOUNDATION_EXPORT BOOL NSFilterBootPolicyMigrationRecorded(NSUserDefaults *defaults, NSString *target,
                                                           NSError **error);
