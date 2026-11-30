//
//  QTABManager.h
//  QuickTrackingABTestSDK
//
//  Created by 付明玉 on 2024/8/21.
//

#import <Foundation/Foundation.h>
#import "QTABTestConfigOptions.h"
#import "QTABTestExperiment.h"

NS_ASSUME_NONNULL_BEGIN

@interface QTABManager : NSObject

- (instancetype)initWithConfigOptions:(QTABTestConfigOptions *)configOptions;

- (instancetype)init;

/// 获取实验结果
/// @param experiment 实验实例对象
- (void)fetchABTestWithExperiment:(QTABTestExperiment *)experiment;

@end

NS_ASSUME_NONNULL_END
