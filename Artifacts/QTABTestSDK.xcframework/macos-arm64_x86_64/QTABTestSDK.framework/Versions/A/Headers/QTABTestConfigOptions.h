//
//  QTABTestConfigOptions.h
//  QuickTrackingABTestSDK
//
//  Created by 付明玉 on 2024/8/20.
//

#import <Foundation/Foundation.h>

typedef void (^OnABTestPropertyChangedBlock)(NSArray * _Nonnull result);

NS_ASSUME_NONNULL_BEGIN

@interface QTABTestConfigOptions : NSObject

/// 获取实验结果 url
@property (nonatomic, copy) NSURL *baseURL;

/// SDK 主动轮询最新实验结果间隔时间（单位：秒），默认10分钟，最小支持10秒，最大支持30分钟，超出使用默认值
@property (nonatomic) NSTimeInterval updateInterval;

@property (nonatomic, assign) BOOL enableLog;

@property (nonatomic, copy) OnABTestPropertyChangedBlock onABTestPropertyChangedBlock;

- (instancetype)init NS_UNAVAILABLE;

/** 初始化方法
 @param urlString 地址链接URL
 @return 实例对象
 */
- (instancetype)initWithURL:(NSString *)urlString NS_DESIGNATED_INITIALIZER;

@end

NS_ASSUME_NONNULL_END
