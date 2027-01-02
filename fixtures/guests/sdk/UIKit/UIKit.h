// Modified to declare a label's preferred width for the wrapping test.
// Declarations of the UIKit, CoreGraphics and QuartzCore interfaces our test apps use, written
// from the public documentation. Not complete, and not Apple's header.
#ifndef VAMP_UIKIT_H
#define VAMP_UIKIT_H

#if __has_include(<Foundation/Foundation.h>)
#import <Foundation/Foundation.h>
#else
// Just enough Foundation until there is a header for it.
#include <stddef.h>
#include <stdbool.h>
typedef bool BOOL;
#define YES ((BOOL)1)
#define NO ((BOOL)0)
#define nil ((id)0)
typedef long NSInteger;
typedef unsigned long NSUInteger;
typedef double NSTimeInterval;
typedef struct _NSRange { NSUInteger location, length; } NSRange;
#define NS_ENUM(type, name) enum name : type name; enum name : type
#define NS_OPTIONS(type, name) enum name : type name; enum name : type
typedef struct objc_class *Class;
typedef struct objc_object { Class isa; } *id;
typedef struct objc_selector *SEL;
@class NSString, NSArray;
@protocol NSObject
- (BOOL)isEqual:(id)object;
- (NSUInteger)hash;
- (Class)class;
- (BOOL)isKindOfClass:(Class)cls;
- (BOOL)respondsToSelector:(SEL)selector;
- (id)performSelector:(SEL)selector withObject:(id)object;
@end
__attribute__((objc_root_class)) @interface NSObject <NSObject> { Class isa; }
+ (instancetype)alloc;
+ (instancetype)new;
+ (Class)class;
- (instancetype)init;
- (void)dealloc;
- (id)copy;
@end
@interface NSString : NSObject
@property (readonly) NSUInteger length;
@property (readonly) const char *UTF8String;
+ (instancetype)stringWithUTF8String:(const char *)text;
+ (instancetype)stringWithFormat:(NSString *)format, ...;
- (BOOL)isEqualToString:(NSString *)other;
@end
@interface NSConstantString : NSString
@end
@interface NSArray<T> : NSObject
@property (readonly) NSUInteger count;
+ (instancetype)arrayWithObjects:(const T __unsafe_unretained [])objects count:(NSUInteger)count;
- (T)objectAtIndex:(NSUInteger)index;
@end
@interface NSIndexPath : NSObject
@end
@class NSSet, NSDictionary, NSURL, NSNotification, NSCoder, NSBundle, NSRunLoop, NSAttributedString;
typedef double CGFloat;
typedef struct CGPoint { CGFloat x, y; } CGPoint;
typedef struct CGSize { CGFloat width, height; } CGSize;
typedef struct CGRect { CGPoint origin; CGSize size; } CGRect;
typedef struct CGAffineTransform { CGFloat a, b, c, d, tx, ty; } CGAffineTransform;
static inline CGPoint CGPointMake(CGFloat x, CGFloat y) { return (CGPoint){x, y}; }
static inline CGSize CGSizeMake(CGFloat width, CGFloat height) { return (CGSize){width, height}; }
static inline CGRect CGRectMake(CGFloat x, CGFloat y, CGFloat width, CGFloat height) { return (CGRect){{x, y}, {width, height}}; }
int printf(const char *, ...);
NSString *NSStringFromClass(Class cls);
#endif

@class NSIndexPath, NSSet, NSDictionary, NSAttributedString, UIView, UIWindow, UIColor, UIFont, UIImage, UITouch, UIEvent, UIViewController,
       UINavigationController, UITabBarController, UIGestureRecognizer, UITraitCollection, UILayoutGuide, CALayer;
#define UIKIT_EXTERN extern

// ---- CoreGraphics ----

typedef struct CGContext *CGContextRef;
typedef struct CGColor *CGColorRef;
typedef const struct CGPath *CGPathRef;
typedef struct CGPath *CGMutablePathRef;
typedef struct CGImage *CGImageRef;
extern const CGRect CGRectZero;
extern const CGAffineTransform CGAffineTransformIdentity;
CGFloat CGRectGetMinX(CGRect), CGRectGetMidX(CGRect), CGRectGetMaxX(CGRect), CGRectGetMinY(CGRect), CGRectGetMidY(CGRect), CGRectGetMaxY(CGRect);
CGFloat CGRectGetWidth(CGRect), CGRectGetHeight(CGRect);
CGRect CGRectInset(CGRect rect, CGFloat dx, CGFloat dy);
bool CGRectContainsPoint(CGRect rect, CGPoint point);
CGAffineTransform CGAffineTransformMakeScale(CGFloat sx, CGFloat sy);
CGAffineTransform CGAffineTransformMakeRotation(CGFloat angle);
CGAffineTransform CGAffineTransformMakeTranslation(CGFloat tx, CGFloat ty);
CGAffineTransform CGAffineTransformConcat(CGAffineTransform, CGAffineTransform);
CGContextRef UIGraphicsGetCurrentContext(void);
void CGContextSaveGState(CGContextRef);
void CGContextRestoreGState(CGContextRef);
void CGContextSetFillColorWithColor(CGContextRef, CGColorRef);
void CGContextSetStrokeColorWithColor(CGContextRef, CGColorRef);
void CGContextSetLineWidth(CGContextRef, CGFloat);
void CGContextFillRect(CGContextRef, CGRect);
void CGContextFillEllipseInRect(CGContextRef, CGRect);
void CGContextMoveToPoint(CGContextRef, CGFloat, CGFloat);
void CGContextAddLineToPoint(CGContextRef, CGFloat, CGFloat);
void CGContextStrokePath(CGContextRef);
void CGContextFillPath(CGContextRef);

typedef struct UIEdgeInsets { CGFloat top, left, bottom, right; } UIEdgeInsets;
typedef struct NSDirectionalEdgeInsets { CGFloat top, leading, bottom, trailing; } NSDirectionalEdgeInsets;
static inline UIEdgeInsets UIEdgeInsetsMake(CGFloat t, CGFloat l, CGFloat b, CGFloat r) { return (UIEdgeInsets){t, l, b, r}; }
static inline NSDirectionalEdgeInsets NSDirectionalEdgeInsetsMake(CGFloat t, CGFloat l, CGFloat b, CGFloat r) { return (NSDirectionalEdgeInsets){t, l, b, r}; }

// ---- QuartzCore ----

@interface CALayer : NSObject
@property CGRect frame, bounds;
@property CGPoint position;
@property CGFloat cornerRadius, borderWidth, shadowRadius;
@property float opacity, shadowOpacity;
@property CGSize shadowOffset;
@property CGColorRef backgroundColor, borderColor, shadowColor;
@property BOOL masksToBounds;
+ (instancetype)layer;
- (void)addSublayer:(CALayer *)layer;
- (void)removeFromSuperlayer;
@end
@interface CAGradientLayer : CALayer
@property (copy) NSArray *colors;
@property CGPoint startPoint, endPoint;
@end
@interface CAShapeLayer : CALayer
@property CGPathRef path;
@property CGColorRef fillColor, strokeColor;
@property CGFloat lineWidth, strokeEnd;
@end

// ---- colors, fonts, images ----

@interface UIColor : NSObject
+ (UIColor *)colorWithRed:(CGFloat)red green:(CGFloat)green blue:(CGFloat)blue alpha:(CGFloat)alpha;
+ (UIColor *)colorWithWhite:(CGFloat)white alpha:(CGFloat)alpha;
- (UIColor *)colorWithAlphaComponent:(CGFloat)alpha;
- (void)setFill;
- (void)setStroke;
@property (readonly) CGColorRef CGColor;
@property (class, readonly) UIColor *whiteColor, *blackColor, *clearColor, *redColor, *lightGrayColor, *systemRedColor, *systemOrangeColor,
    *systemYellowColor, *systemGreenColor, *systemBlueColor, *systemIndigoColor, *systemPurpleColor, *systemPinkColor, *systemTealColor, *systemGrayColor,
    *systemGray5Color, *systemGray6Color, *labelColor, *secondaryLabelColor, *tertiaryLabelColor, *systemBackgroundColor,
    *secondarySystemBackgroundColor, *systemGroupedBackgroundColor, *separatorColor;
@end
typedef CGFloat UIFontWeight;
extern const UIFontWeight UIFontWeightRegular, UIFontWeightMedium, UIFontWeightSemibold, UIFontWeightBold;
typedef NSString *UIFontTextStyle;
extern UIFontTextStyle const UIFontTextStyleLargeTitle, UIFontTextStyleTitle1, UIFontTextStyleTitle2, UIFontTextStyleHeadline, UIFontTextStyleBody,
    UIFontTextStyleSubheadline, UIFontTextStyleFootnote, UIFontTextStyleCaption1;
@interface UIFont : NSObject
+ (UIFont *)systemFontOfSize:(CGFloat)size;
+ (UIFont *)systemFontOfSize:(CGFloat)size weight:(UIFontWeight)weight;
+ (UIFont *)boldSystemFontOfSize:(CGFloat)size;
+ (UIFont *)preferredFontForTextStyle:(UIFontTextStyle)style;
@property (readonly) CGFloat pointSize, lineHeight, ascender;
@end
@interface UIImage : NSObject
+ (UIImage *)systemImageNamed:(NSString *)name;
+ (UIImage *)imageNamed:(NSString *)name;
@property (readonly) CGSize size;
@end
@interface UIBezierPath : NSObject
+ (instancetype)bezierPathWithOvalInRect:(CGRect)rect;
+ (instancetype)bezierPathWithRoundedRect:(CGRect)rect cornerRadius:(CGFloat)radius;
+ (instancetype)bezierPathWithArcCenter:(CGPoint)center radius:(CGFloat)radius startAngle:(CGFloat)start endAngle:(CGFloat)end clockwise:(BOOL)clockwise;
- (void)moveToPoint:(CGPoint)point;
- (void)addLineToPoint:(CGPoint)point;
- (void)fill;
- (void)stroke;
@property CGFloat lineWidth;
@property (nonatomic) CGPathRef CGPath;
@end

// ---- Auto Layout ----

typedef float UILayoutPriority;
typedef NS_ENUM(NSInteger, UILayoutConstraintAxis) { UILayoutConstraintAxisHorizontal, UILayoutConstraintAxisVertical };
@interface NSLayoutConstraint : NSObject
@property CGFloat constant;
@property UILayoutPriority priority;
@property (getter=isActive) BOOL active;
+ (void)activateConstraints:(NSArray<NSLayoutConstraint *> *)constraints;
+ (void)deactivateConstraints:(NSArray<NSLayoutConstraint *> *)constraints;
@end
@class NSLayoutXAxisAnchor, NSLayoutYAxisAnchor, NSLayoutDimension;
@interface NSLayoutAnchor<T> : NSObject
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor<T> *)anchor;
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor<T> *)anchor constant:(CGFloat)constant;
- (NSLayoutConstraint *)constraintGreaterThanOrEqualToAnchor:(NSLayoutAnchor<T> *)anchor constant:(CGFloat)constant;
- (NSLayoutConstraint *)constraintLessThanOrEqualToAnchor:(NSLayoutAnchor<T> *)anchor constant:(CGFloat)constant;
@end
@interface NSLayoutXAxisAnchor : NSLayoutAnchor<NSLayoutXAxisAnchor *>
@end
@interface NSLayoutYAxisAnchor : NSLayoutAnchor<NSLayoutYAxisAnchor *>
@end
@interface NSLayoutDimension : NSLayoutAnchor<NSLayoutDimension *>
- (NSLayoutConstraint *)constraintEqualToConstant:(CGFloat)constant;
- (NSLayoutConstraint *)constraintGreaterThanOrEqualToConstant:(CGFloat)constant;
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutDimension *)anchor multiplier:(CGFloat)multiplier;
@end
#define VAMP_ANCHORS \
    @property (readonly) NSLayoutXAxisAnchor *leadingAnchor, *trailingAnchor, *leftAnchor, *rightAnchor, *centerXAnchor; \
    @property (readonly) NSLayoutYAxisAnchor *topAnchor, *bottomAnchor, *centerYAnchor; \
    @property (readonly) NSLayoutDimension *widthAnchor, *heightAnchor;
@interface UILayoutGuide : NSObject
VAMP_ANCHORS
@property (readonly) CGRect layoutFrame;
@end

// ---- responders and views ----

@interface UIResponder : NSObject
@property (readonly) UIResponder *nextResponder;
- (BOOL)becomeFirstResponder;
- (BOOL)resignFirstResponder;
- (BOOL)isFirstResponder;
- (void)touchesBegan:(NSSet *)touches withEvent:(UIEvent *)event;
- (void)touchesMoved:(NSSet *)touches withEvent:(UIEvent *)event;
- (void)touchesEnded:(NSSet *)touches withEvent:(UIEvent *)event;
@end
typedef NS_ENUM(NSInteger, UIViewContentMode) { UIViewContentModeScaleToFill, UIViewContentModeScaleAspectFit, UIViewContentModeScaleAspectFill, UIViewContentModeRedraw, UIViewContentModeCenter };
typedef NS_OPTIONS(NSUInteger, UIViewAutoresizing) { UIViewAutoresizingFlexibleWidth = 2, UIViewAutoresizingFlexibleHeight = 16 };
typedef NS_OPTIONS(NSUInteger, UIViewAnimationOptions) { UIViewAnimationOptionRepeat = 8, UIViewAnimationOptionAutoreverse = 16, UIViewAnimationOptionCurveEaseOut = 2 << 16 };
@interface UIView : UIResponder
@property (nonatomic, copy) NSString *accessibilityIdentifier;
- (instancetype)initWithFrame:(CGRect)frame;
@property (nonatomic) CGRect frame, bounds;
@property (nonatomic) CGPoint center;
@property (nonatomic) CGAffineTransform transform;
@property (nonatomic) CGFloat alpha;
@property (nonatomic, getter=isHidden) BOOL hidden;
@property (nonatomic) BOOL clipsToBounds, translatesAutoresizingMaskIntoConstraints, autoresizesSubviews;
@property (nonatomic, getter=isUserInteractionEnabled) BOOL userInteractionEnabled;
@property (nonatomic, copy) UIColor *backgroundColor;
@property (nonatomic, strong) UIColor *tintColor;
@property (nonatomic) UIViewContentMode contentMode;
@property (nonatomic) UIViewAutoresizing autoresizingMask;
@property (nonatomic) NSInteger tag;
@property (nonatomic, copy) NSString *accessibilityLabel;
@property (nonatomic) NSInteger overrideUserInterfaceStyle;
@property (nonatomic, readonly) CALayer *layer;
@property (nonatomic, readonly) UIView *superview;
@property (nonatomic, readonly) UIWindow *window;
@property (nonatomic, readonly) NSArray<UIView *> *subviews;
@property (nonatomic, readonly) UIEdgeInsets safeAreaInsets;
@property (nonatomic, readonly) CGSize intrinsicContentSize;
@property (nonatomic, readonly) UILayoutGuide *safeAreaLayoutGuide, *layoutMarginsGuide;
VAMP_ANCHORS
@property (readonly) NSLayoutYAxisAnchor *firstBaselineAnchor, *lastBaselineAnchor;
+ (Class)layerClass;
- (void)addSubview:(UIView *)view;
- (void)insertSubview:(UIView *)view atIndex:(NSInteger)index;
- (void)removeFromSuperview;
- (void)setNeedsLayout;
- (void)layoutIfNeeded;
- (void)layoutSubviews;
- (void)setNeedsDisplay;
- (void)drawRect:(CGRect)rect;
- (void)sizeToFit;
- (CGSize)sizeThatFits:(CGSize)size;
- (void)invalidateIntrinsicContentSize;
- (void)setContentHuggingPriority:(UILayoutPriority)priority forAxis:(UILayoutConstraintAxis)axis;
- (void)setContentCompressionResistancePriority:(UILayoutPriority)priority forAxis:(UILayoutConstraintAxis)axis;
- (void)addGestureRecognizer:(UIGestureRecognizer *)recognizer;
- (BOOL)endEditing:(BOOL)force;
+ (void)animateWithDuration:(NSTimeInterval)duration animations:(void (^)(void))animations;
+ (void)animateWithDuration:(NSTimeInterval)duration animations:(void (^)(void))animations completion:(void (^)(BOOL finished))completion;
+ (void)animateWithDuration:(NSTimeInterval)duration delay:(NSTimeInterval)delay options:(UIViewAnimationOptions)options animations:(void (^)(void))animations completion:(void (^)(BOOL finished))completion;
+ (void)animateWithDuration:(NSTimeInterval)duration delay:(NSTimeInterval)delay usingSpringWithDamping:(CGFloat)damping initialSpringVelocity:(CGFloat)velocity options:(UIViewAnimationOptions)options animations:(void (^)(void))animations completion:(void (^)(BOOL finished))completion;
@end
@interface UIWindow : UIView
@property (nonatomic, strong) UIViewController *rootViewController;
- (void)makeKeyAndVisible;
@end
@interface UIScreen : NSObject
@property (class, readonly) UIScreen *mainScreen;
@property (readonly) CGRect bounds;
@property (readonly) CGFloat scale;
@end

typedef NS_ENUM(NSInteger, UIGestureRecognizerState) { UIGestureRecognizerStatePossible, UIGestureRecognizerStateBegan, UIGestureRecognizerStateChanged, UIGestureRecognizerStateEnded, UIGestureRecognizerStateCancelled, UIGestureRecognizerStateFailed };
@interface UIGestureRecognizer : NSObject
- (instancetype)initWithTarget:(id)target action:(SEL)action;
@property (nonatomic, readonly) UIGestureRecognizerState state;
@property (nonatomic, readonly) UIView *view;
- (CGPoint)locationInView:(UIView *)view;
- (void)requireGestureRecognizerToFail:(UIGestureRecognizer *)other;
@end
@interface UITapGestureRecognizer : UIGestureRecognizer
@property (nonatomic) NSUInteger numberOfTapsRequired;
@end
@interface UIPanGestureRecognizer : UIGestureRecognizer
- (CGPoint)translationInView:(UIView *)view;
- (void)setTranslation:(CGPoint)translation inView:(UIView *)view;
- (CGPoint)velocityInView:(UIView *)view;
@end
@interface UILongPressGestureRecognizer : UIGestureRecognizer
@property (nonatomic) NSTimeInterval minimumPressDuration;
@end

enum { UIUserInterfaceStyleUnspecified, UIUserInterfaceStyleLight, UIUserInterfaceStyleDark };

// ---- labels and controls ----

typedef NS_ENUM(NSInteger, NSTextAlignment) { NSTextAlignmentLeft, NSTextAlignmentCenter, NSTextAlignmentRight, NSTextAlignmentJustified, NSTextAlignmentNatural };
@interface UILabel : UIView
@property (nonatomic, copy) NSString *text;
@property (nonatomic, strong) UIFont *font;
@property (nonatomic, strong) UIColor *textColor;
@property (nonatomic) NSTextAlignment textAlignment;
@property (nonatomic) NSInteger numberOfLines;
@property (nonatomic) CGFloat preferredMaxLayoutWidth;
@end
@interface UIImageView : UIView
- (instancetype)initWithImage:(UIImage *)image;
@property (nonatomic, strong) UIImage *image;
@end
typedef NS_OPTIONS(NSUInteger, UIControlEvents) {
    UIControlEventTouchDown = 1, UIControlEventTouchUpInside = 1 << 6, UIControlEventValueChanged = 1 << 12, UIControlEventPrimaryActionTriggered = 1 << 13,
    UIControlEventEditingDidBegin = 1 << 16, UIControlEventEditingChanged = 1 << 17, UIControlEventEditingDidEnd = 1 << 18, UIControlEventEditingDidEndOnExit = 1 << 19
};
typedef NS_OPTIONS(NSUInteger, UIControlState) { UIControlStateNormal = 0, UIControlStateHighlighted = 1, UIControlStateDisabled = 2, UIControlStateSelected = 4 };
@interface UIAction : NSObject
+ (instancetype)actionWithHandler:(void (^)(UIAction *action))handler;
+ (instancetype)actionWithTitle:(NSString *)title image:(UIImage *)image identifier:(NSString *)identifier handler:(void (^)(UIAction *action))handler;
@property (nonatomic, copy) NSString *title;
@property (nonatomic, readonly) id sender;
@end
@interface UIMenu : NSObject
+ (UIMenu *)menuWithTitle:(NSString *)title children:(NSArray *)children;
@end
@interface UIControl : UIView
@property (nonatomic, getter=isEnabled) BOOL enabled;
@property (nonatomic, getter=isSelected) BOOL selected;
@property (nonatomic, getter=isHighlighted) BOOL highlighted;
- (void)addTarget:(id)target action:(SEL)action forControlEvents:(UIControlEvents)events;
- (void)addAction:(UIAction *)action forControlEvents:(UIControlEvents)events;
- (void)sendActionsForControlEvents:(UIControlEvents)events;
@end
typedef NS_ENUM(NSInteger, UIButtonType) { UIButtonTypeCustom, UIButtonTypeSystem };
@interface UIButtonConfiguration : NSObject
+ (instancetype)plainButtonConfiguration;
+ (instancetype)grayButtonConfiguration;
+ (instancetype)tintedButtonConfiguration;
+ (instancetype)filledButtonConfiguration;
@property (nonatomic, copy) NSString *title, *subtitle;
@property (nonatomic, strong) UIImage *image;
@property (nonatomic) CGFloat imagePadding;
@property (nonatomic, strong) UIColor *baseBackgroundColor, *baseForegroundColor;
@property (nonatomic) NSDirectionalEdgeInsets contentInsets;
@property (nonatomic) NSInteger cornerStyle, buttonSize;
@property (nonatomic) BOOL showsActivityIndicator;
@end
@interface UIButton : UIControl
+ (instancetype)buttonWithType:(UIButtonType)type;
+ (instancetype)buttonWithConfiguration:(UIButtonConfiguration *)configuration primaryAction:(UIAction *)action;
@property (nonatomic, copy) UIButtonConfiguration *configuration;
@property (nonatomic, readonly) UILabel *titleLabel;
@property (nonatomic, copy) UIMenu *menu;
@property (nonatomic) BOOL showsMenuAsPrimaryAction;
- (void)setTitle:(NSString *)title forState:(UIControlState)state;
- (void)setTitleColor:(UIColor *)color forState:(UIControlState)state;
- (void)setImage:(UIImage *)image forState:(UIControlState)state;
@end
@interface UISwitch : UIControl
@property (nonatomic, getter=isOn) BOOL on;
- (void)setOn:(BOOL)on animated:(BOOL)animated;
@end
@interface UISlider : UIControl
@property (nonatomic) float value, minimumValue, maximumValue;
@end
@interface UIStepper : UIControl
@property (nonatomic) double value, minimumValue, maximumValue, stepValue;
@property (nonatomic) BOOL autorepeat, wraps;
@property (nonatomic, getter=isContinuous) BOOL continuous;
- (void)setIncrementImage:(UIImage *)image forState:(UIControlState)state;
- (void)setDecrementImage:(UIImage *)image forState:(UIControlState)state;
@end
@interface UISegmentedControl : UIControl
- (instancetype)initWithItems:(NSArray *)items;
@property (nonatomic) NSInteger selectedSegmentIndex;
- (NSString *)titleForSegmentAtIndex:(NSUInteger)index;
- (instancetype)initWithFrame:(CGRect)frame actions:(NSArray<UIAction *> *)actions;
- (void)insertSegmentWithTitle:(NSString *)title atIndex:(NSUInteger)index animated:(BOOL)animated;
- (void)removeSegmentAtIndex:(NSUInteger)index animated:(BOOL)animated;
- (void)setWidth:(CGFloat)width forSegmentAtIndex:(NSUInteger)index;
- (CGFloat)widthForSegmentAtIndex:(NSUInteger)index;
- (void)setEnabled:(BOOL)enabled forSegmentAtIndex:(NSUInteger)index;
- (NSInteger)segmentIndexForActionIdentifier:(NSString *)identifier;
@property (nonatomic) BOOL apportionsSegmentWidthsByContent;
@property (nonatomic, getter=isMomentary) BOOL momentary;
@end
@interface UIProgressView : UIView
@property (nonatomic) float progress;
- (void)setProgress:(float)progress animated:(BOOL)animated;
@end
@interface UIActivityIndicatorView : UIView
- (instancetype)initWithActivityIndicatorStyle:(NSInteger)style;
- (void)startAnimating;
- (void)stopAnimating;
@end
typedef NS_ENUM(NSInteger, UITextBorderStyle) { UITextBorderStyleNone, UITextBorderStyleLine, UITextBorderStyleBezel, UITextBorderStyleRoundedRect };
typedef NS_ENUM(NSInteger, UITextFieldViewMode) { UITextFieldViewModeNever, UITextFieldViewModeWhileEditing, UITextFieldViewModeUnlessEditing, UITextFieldViewModeAlways };
@class UITextField, UITextView;
@protocol UITextFieldDelegate <NSObject>
@optional
- (BOOL)textFieldShouldReturn:(UITextField *)field;
- (BOOL)textField:(UITextField *)field shouldChangeCharactersInRange:(NSRange)range replacementString:(NSString *)string;
- (void)textFieldDidBeginEditing:(UITextField *)field;
- (void)textFieldDidEndEditing:(UITextField *)field;
@end
@interface UITextField : UIControl
@property (nonatomic, copy) NSString *text, *placeholder;
@property (nonatomic, strong) UIFont *font;
@property (nonatomic) UITextBorderStyle borderStyle;
@property (nonatomic) UITextFieldViewMode clearButtonMode;
@property (nonatomic, getter=isSecureTextEntry) BOOL secureTextEntry;
@property (nonatomic, weak) id<UITextFieldDelegate> delegate;
@end
@interface UISearchTextField : UITextField
@end
@class UISearchBar;
@protocol UISearchBarDelegate <NSObject>
@optional
- (void)searchBar:(UISearchBar *)bar textDidChange:(NSString *)text;
- (void)searchBarSearchButtonClicked:(UISearchBar *)bar;
- (void)searchBarCancelButtonClicked:(UISearchBar *)bar;
@end
@interface UISearchBar : UIView
@property (nonatomic, copy) NSString *text, *placeholder;
@property (nonatomic, weak) id<UISearchBarDelegate> delegate;
@property (nonatomic) BOOL showsCancelButton;
@end
@interface UIStackView : UIView
- (instancetype)initWithArrangedSubviews:(NSArray<UIView *> *)views;
@property (nonatomic) UILayoutConstraintAxis axis;
@property (nonatomic) NSInteger distribution, alignment;
@property (nonatomic) CGFloat spacing;
- (void)addArrangedSubview:(UIView *)view;
- (void)removeArrangedSubview:(UIView *)view;
- (void)setCustomSpacing:(CGFloat)spacing afterView:(UIView *)view;
@end
enum { UIStackViewDistributionFill, UIStackViewDistributionFillEqually, UIStackViewDistributionFillProportionally, UIStackViewDistributionEqualSpacing, UIStackViewDistributionEqualCentering };
enum { UIStackViewAlignmentFill, UIStackViewAlignmentLeading, UIStackViewAlignmentFirstBaseline, UIStackViewAlignmentCenter, UIStackViewAlignmentTrailing, UIStackViewAlignmentLastBaseline };

// ---- scroll and table views ----

@class UIScrollView, UITableView, UITableViewCell;
@protocol UIScrollViewDelegate <NSObject>
@optional
- (void)scrollViewDidScroll:(UIScrollView *)view;
- (void)scrollViewWillBeginDragging:(UIScrollView *)view;
- (void)scrollViewDidEndDecelerating:(UIScrollView *)view;
- (UIView *)viewForZoomingInScrollView:(UIScrollView *)view;
- (void)scrollViewWillBeginZooming:(UIScrollView *)view withView:(UIView *)zoomed;
- (void)scrollViewDidZoom:(UIScrollView *)view;
- (void)scrollViewDidEndZooming:(UIScrollView *)view withView:(UIView *)zoomed atScale:(CGFloat)scale;
@end
@interface UIScrollView : UIView
@property (nonatomic) CGPoint contentOffset;
@property (nonatomic) CGSize contentSize;
@property (nonatomic) UIEdgeInsets contentInset;
@property (nonatomic, readonly) UIEdgeInsets adjustedContentInset;
@property (nonatomic, getter=isPagingEnabled) BOOL pagingEnabled;
@property (nonatomic) BOOL alwaysBounceVertical;
@property (nonatomic, weak) id<UIScrollViewDelegate> delegate;
@property (nonatomic, readonly) UILayoutGuide *contentLayoutGuide, *frameLayoutGuide;
- (void)setContentOffset:(CGPoint)offset animated:(BOOL)animated;
@property (nonatomic) CGFloat minimumZoomScale, maximumZoomScale, zoomScale;
- (void)setZoomScale:(CGFloat)scale animated:(BOOL)animated;
- (void)zoomToRect:(CGRect)rect animated:(BOOL)animated;
@end
@protocol UITextViewDelegate <UIScrollViewDelegate>
@optional
- (void)textViewDidChange:(UITextView *)view;
@end
@interface UITextView : UIScrollView
@property (nonatomic, copy) NSString *text;
@property (nonatomic, strong) UIFont *font;
@property (nonatomic) BOOL editable;
@property (nonatomic, weak) id<UITextViewDelegate> delegate;
@end
@interface NSIndexPath (VampUIKit)
+ (NSIndexPath *)indexPathForRow:(NSInteger)row inSection:(NSInteger)section;
@property (nonatomic, readonly) NSInteger row, section;
@end
@protocol UITableViewDataSource <NSObject>
- (NSInteger)tableView:(UITableView *)table numberOfRowsInSection:(NSInteger)section;
- (UITableViewCell *)tableView:(UITableView *)table cellForRowAtIndexPath:(NSIndexPath *)path;
@optional
- (NSInteger)numberOfSectionsInTableView:(UITableView *)table;
- (NSString *)tableView:(UITableView *)table titleForHeaderInSection:(NSInteger)section;
@end
@protocol UITableViewDelegate <UIScrollViewDelegate>
@optional
- (void)tableView:(UITableView *)table didSelectRowAtIndexPath:(NSIndexPath *)path;
- (CGFloat)tableView:(UITableView *)table heightForRowAtIndexPath:(NSIndexPath *)path;
@end
typedef NS_ENUM(NSInteger, UITableViewStyle) { UITableViewStylePlain, UITableViewStyleGrouped, UITableViewStyleInsetGrouped };
typedef NS_ENUM(NSInteger, UITableViewCellStyle) { UITableViewCellStyleDefault, UITableViewCellStyleValue1, UITableViewCellStyleValue2, UITableViewCellStyleSubtitle };
typedef NS_ENUM(NSInteger, UITableViewCellAccessoryType) { UITableViewCellAccessoryNone, UITableViewCellAccessoryDisclosureIndicator, UITableViewCellAccessoryDetailDisclosureButton, UITableViewCellAccessoryCheckmark };
typedef NS_ENUM(NSInteger, UITableViewRowAnimation) { UITableViewRowAnimationFade, UITableViewRowAnimationAutomatic = 100 };
typedef NS_ENUM(NSInteger, UITableViewScrollPosition) { UITableViewScrollPositionNone, UITableViewScrollPositionTop, UITableViewScrollPositionMiddle, UITableViewScrollPositionBottom };
@interface UITableView : UIScrollView
- (instancetype)initWithFrame:(CGRect)frame style:(UITableViewStyle)style;
@property (nonatomic, weak) id<UITableViewDataSource> dataSource;
@property (nonatomic, weak) id<UITableViewDelegate> delegate;
@property (nonatomic) CGFloat rowHeight, estimatedRowHeight;
@property (nonatomic, strong) UIView *tableHeaderView, *tableFooterView;
- (void)registerClass:(Class)cls forCellReuseIdentifier:(NSString *)identifier;
- (__kindof UITableViewCell *)dequeueReusableCellWithIdentifier:(NSString *)identifier forIndexPath:(NSIndexPath *)path;
- (__kindof UITableViewCell *)dequeueReusableCellWithIdentifier:(NSString *)identifier;
- (void)reloadData;
- (void)insertRowsAtIndexPaths:(NSArray<NSIndexPath *> *)paths withRowAnimation:(UITableViewRowAnimation)animation;
- (void)deleteRowsAtIndexPaths:(NSArray<NSIndexPath *> *)paths withRowAnimation:(UITableViewRowAnimation)animation;
- (void)reloadRowsAtIndexPaths:(NSArray<NSIndexPath *> *)paths withRowAnimation:(UITableViewRowAnimation)animation;
- (void)deselectRowAtIndexPath:(NSIndexPath *)path animated:(BOOL)animated;
- (void)scrollToRowAtIndexPath:(NSIndexPath *)path atScrollPosition:(UITableViewScrollPosition)position animated:(BOOL)animated;
@property (nonatomic, readonly) NSIndexPath *indexPathForSelectedRow;
@end
@interface UITableViewCell : UIView
- (instancetype)initWithStyle:(UITableViewCellStyle)style reuseIdentifier:(NSString *)identifier;
@property (nonatomic, readonly) UILabel *textLabel, *detailTextLabel;
@property (nonatomic, readonly) UIImageView *imageView;
@property (nonatomic, readonly) UIView *contentView;
@property (nonatomic) UITableViewCellAccessoryType accessoryType;
@property (nonatomic, strong) UIView *accessoryView;
@property (nonatomic) NSInteger selectionStyle;
- (void)prepareForReuse;
@end

// ---- view controllers ----

@class UIBarButtonItem, UITabBarItem;
@interface UINavigationItem : NSObject
@property (nonatomic, copy) NSString *title;
@property (nonatomic, strong) UIBarButtonItem *leftBarButtonItem, *rightBarButtonItem;
@property (nonatomic) NSInteger largeTitleDisplayMode;
@end
@interface UIViewController : UIResponder
- (instancetype)initWithNibName:(NSString *)name bundle:(id)bundle;
@property (nonatomic, strong) UIView *view;
@property (nonatomic, copy) NSString *title;
@property (nonatomic, readonly) UINavigationItem *navigationItem;
@property (nonatomic, readonly) UINavigationController *navigationController;
@property (nonatomic, readonly) UITabBarController *tabBarController;
@property (nonatomic, strong) UITabBarItem *tabBarItem;
@property (nonatomic, readonly) UIViewController *presentedViewController, *presentingViewController;
@property (nonatomic) NSInteger modalPresentationStyle;
@property (nonatomic) BOOL hidesBottomBarWhenPushed;
- (void)loadView;
- (void)viewDidLoad;
- (void)viewWillAppear:(BOOL)animated;
- (void)viewDidAppear:(BOOL)animated;
- (void)viewWillDisappear:(BOOL)animated;
- (void)viewDidDisappear:(BOOL)animated;
- (void)viewDidLayoutSubviews;
- (void)presentViewController:(UIViewController *)controller animated:(BOOL)animated completion:(void (^)(void))completion;
- (void)dismissViewControllerAnimated:(BOOL)animated completion:(void (^)(void))completion;
@end
@interface UITableViewController : UIViewController <UITableViewDataSource, UITableViewDelegate>
- (instancetype)initWithStyle:(UITableViewStyle)style;
@property (nonatomic, strong) UITableView *tableView;
@end
enum { UIModalPresentationFullScreen = 0, UIModalPresentationPageSheet = 1, UIModalPresentationAutomatic = -2 };
@interface UINavigationBar : UIView
@property (nonatomic) BOOL prefersLargeTitles;
@end
@interface UINavigationController : UIViewController
- (instancetype)initWithRootViewController:(UIViewController *)root;
@property (nonatomic, readonly) UINavigationBar *navigationBar;
@property (nonatomic, copy) NSArray<UIViewController *> *viewControllers;
- (void)pushViewController:(UIViewController *)controller animated:(BOOL)animated;
- (UIViewController *)popViewControllerAnimated:(BOOL)animated;
@end
@interface UITabBarItem : NSObject
- (instancetype)initWithTitle:(NSString *)title image:(UIImage *)image tag:(NSInteger)tag;
@property (nonatomic, copy) NSString *badgeValue;
@end
@interface UITabBarController : UIViewController
@property (nonatomic, copy) NSArray<UIViewController *> *viewControllers;
@property (nonatomic) NSUInteger selectedIndex;
@end
typedef NS_ENUM(NSInteger, UIBarButtonSystemItem) { UIBarButtonSystemItemDone, UIBarButtonSystemItemCancel, UIBarButtonSystemItemEdit, UIBarButtonSystemItemSave, UIBarButtonSystemItemAdd };
@interface UIBarButtonItem : NSObject
- (instancetype)initWithBarButtonSystemItem:(UIBarButtonSystemItem)item target:(id)target action:(SEL)action;
- (instancetype)initWithTitle:(NSString *)title style:(NSInteger)style target:(id)target action:(SEL)action;
@end
@interface UIAlertAction : NSObject
+ (instancetype)actionWithTitle:(NSString *)title style:(NSInteger)style handler:(void (^)(UIAlertAction *action))handler;
@end
enum { UIAlertActionStyleDefault, UIAlertActionStyleCancel, UIAlertActionStyleDestructive };
enum { UIAlertControllerStyleActionSheet, UIAlertControllerStyleAlert };
@interface UIAlertController : UIViewController
+ (instancetype)alertControllerWithTitle:(NSString *)title message:(NSString *)message preferredStyle:(NSInteger)style;
- (void)addAction:(UIAlertAction *)action;
- (void)addTextFieldWithConfigurationHandler:(void (^)(UITextField *field))configure;
@property (nonatomic, readonly) NSArray<UITextField *> *textFields;
@end

// ---- pages ----

@class UIPageViewController;
@protocol UIPageViewControllerDataSource <NSObject>
- (UIViewController *)pageViewController:(UIPageViewController *)pages viewControllerBeforeViewController:(UIViewController *)page;
- (UIViewController *)pageViewController:(UIPageViewController *)pages viewControllerAfterViewController:(UIViewController *)page;
@optional
- (NSInteger)presentationCountForPageViewController:(UIPageViewController *)pages;
- (NSInteger)presentationIndexForPageViewController:(UIPageViewController *)pages;
@end
@protocol UIPageViewControllerDelegate <NSObject>
@optional
- (void)pageViewController:(UIPageViewController *)pages willTransitionToViewControllers:(NSArray<UIViewController *> *)next;
- (void)pageViewController:(UIPageViewController *)pages didFinishAnimating:(BOOL)finished previousViewControllers:(NSArray<UIViewController *> *)before transitionCompleted:(BOOL)turned;
@end
@interface UIPageViewController : UIViewController
- (instancetype)initWithTransitionStyle:(NSInteger)style navigationOrientation:(NSInteger)way options:(NSDictionary *)options;
@property (nonatomic, weak) id<UIPageViewControllerDataSource> dataSource;
@property (nonatomic, weak) id<UIPageViewControllerDelegate> delegate;
@property (nonatomic, readonly) NSArray<UIViewController *> *viewControllers;
- (void)setViewControllers:(NSArray<UIViewController *> *)pages direction:(NSInteger)direction animated:(BOOL)animated completion:(void (^)(BOOL finished))done;
@end
extern NSString *const UIPageViewControllerOptionInterPageSpacingKey;

// ---- wheels ----

@class UIPickerView;
@protocol UIPickerViewDataSource <NSObject>
- (NSInteger)numberOfComponentsInPickerView:(UIPickerView *)picker;
- (NSInteger)pickerView:(UIPickerView *)picker numberOfRowsInComponent:(NSInteger)column;
@end
@protocol UIPickerViewDelegate <NSObject>
@optional
- (CGFloat)pickerView:(UIPickerView *)picker rowHeightForComponent:(NSInteger)column;
- (NSString *)pickerView:(UIPickerView *)picker titleForRow:(NSInteger)row forComponent:(NSInteger)column;
- (UIView *)pickerView:(UIPickerView *)picker viewForRow:(NSInteger)row forComponent:(NSInteger)column reusingView:(UIView *)old;
- (void)pickerView:(UIPickerView *)picker didSelectRow:(NSInteger)row inComponent:(NSInteger)column;
@end
@interface UIPickerView : UIView
@property (nonatomic, weak) id<UIPickerViewDataSource> dataSource;
@property (nonatomic, weak) id<UIPickerViewDelegate> delegate;
- (NSInteger)selectedRowInComponent:(NSInteger)column;
- (void)selectRow:(NSInteger)row inComponent:(NSInteger)column animated:(BOOL)animated;
- (void)reloadAllComponents;
@end

typedef NS_ENUM(NSInteger, UIDatePickerMode) { UIDatePickerModeTime, UIDatePickerModeDate, UIDatePickerModeDateAndTime, UIDatePickerModeCountDownTimer };
typedef NS_ENUM(NSInteger, UIDatePickerStyle) { UIDatePickerStyleAutomatic, UIDatePickerStyleWheels, UIDatePickerStyleCompact, UIDatePickerStyleInline };
@interface UIDatePicker : UIControl
@property (nonatomic, strong) NSDate *date;
@property (nonatomic, strong) NSDate *minimumDate, *maximumDate;
@property (nonatomic, strong) NSTimeZone *timeZone;
@property (nonatomic, strong) NSLocale *locale;
@property (nonatomic) UIDatePickerMode datePickerMode;
@property (nonatomic) UIDatePickerStyle preferredDatePickerStyle;
@property (nonatomic, readonly) UIDatePickerStyle datePickerStyle;
@property (nonatomic) NSTimeInterval countDownDuration;
@property (nonatomic) NSInteger minuteInterval;
- (void)setDate:(NSDate *)date animated:(BOOL)animated;
@end

// ---- collections ----

@class UICollectionView, UICollectionViewLayout, UICollectionViewLayoutAttributes, NSCollectionLayoutSection;
typedef NS_ENUM(NSInteger, UICollectionViewScrollDirection) { UICollectionViewScrollDirectionVertical, UICollectionViewScrollDirectionHorizontal };
typedef NS_OPTIONS(NSUInteger, UICollectionViewScrollPosition) { UICollectionViewScrollPositionNone = 0, UICollectionViewScrollPositionTop = 1, UICollectionViewScrollPositionCenteredVertically = 2, UICollectionViewScrollPositionBottom = 4, UICollectionViewScrollPositionLeft = 8, UICollectionViewScrollPositionCenteredHorizontally = 16, UICollectionViewScrollPositionRight = 32 };
extern NSString *const UICollectionElementKindSectionHeader;
extern NSString *const UICollectionElementKindSectionFooter;
extern const CGSize UICollectionViewFlowLayoutAutomaticSize;
@interface NSIndexPath (VampItems)
+ (NSIndexPath *)indexPathForItem:(NSInteger)item inSection:(NSInteger)section;
@property (nonatomic, readonly) NSInteger item;
@end
@interface UICollectionReusableView : UIView
@property (nonatomic, readonly) NSString *reuseIdentifier;
- (void)prepareForReuse;
- (void)applyLayoutAttributes:(UICollectionViewLayoutAttributes *)attributes;
@end
@interface UICollectionViewCell : UICollectionReusableView
@property (nonatomic, readonly) UIView *contentView;
@property (nonatomic, getter=isSelected) BOOL selected;
@property (nonatomic, getter=isHighlighted) BOOL highlighted;
@property (nonatomic, strong) UIView *backgroundView, *selectedBackgroundView;
@property (nonatomic, copy) id contentConfiguration;
@end
@interface UICollectionViewListCell : UICollectionViewCell
- (id)defaultContentConfiguration;
@end
@interface UICollectionViewLayoutAttributes : NSObject <NSCopying>
+ (instancetype)layoutAttributesForCellWithIndexPath:(NSIndexPath *)path;
@property (nonatomic) CGRect frame;
@property (nonatomic) CGPoint center;
@property (nonatomic) CGSize size;
@property (nonatomic) CGAffineTransform transform;
@property (nonatomic) CGFloat alpha;
@property (nonatomic) NSInteger zIndex;
@property (nonatomic, strong) NSIndexPath *indexPath;
@end
@protocol UICollectionViewDataSource <NSObject>
- (NSInteger)collectionView:(UICollectionView *)view numberOfItemsInSection:(NSInteger)section;
- (UICollectionViewCell *)collectionView:(UICollectionView *)view cellForItemAtIndexPath:(NSIndexPath *)path;
@optional
- (NSInteger)numberOfSectionsInCollectionView:(UICollectionView *)view;
- (UICollectionReusableView *)collectionView:(UICollectionView *)view viewForSupplementaryElementOfKind:(NSString *)kind atIndexPath:(NSIndexPath *)path;
@end
@protocol UICollectionViewDelegate <UIScrollViewDelegate>
@optional
- (BOOL)collectionView:(UICollectionView *)view shouldSelectItemAtIndexPath:(NSIndexPath *)path;
- (void)collectionView:(UICollectionView *)view didSelectItemAtIndexPath:(NSIndexPath *)path;
- (void)collectionView:(UICollectionView *)view didDeselectItemAtIndexPath:(NSIndexPath *)path;
@end
@protocol UICollectionViewDelegateFlowLayout <UICollectionViewDelegate>
@optional
- (CGSize)collectionView:(UICollectionView *)view layout:(UICollectionViewLayout *)layout sizeForItemAtIndexPath:(NSIndexPath *)path;
- (CGSize)collectionView:(UICollectionView *)view layout:(UICollectionViewLayout *)layout referenceSizeForHeaderInSection:(NSInteger)section;
@end
@interface UICollectionViewLayout : NSObject
@property (nonatomic, readonly) UICollectionView *collectionView;
@property (nonatomic, readonly) CGSize collectionViewContentSize;
- (void)invalidateLayout;
- (void)prepareLayout;
- (NSArray<UICollectionViewLayoutAttributes *> *)layoutAttributesForElementsInRect:(CGRect)rect;
- (UICollectionViewLayoutAttributes *)layoutAttributesForItemAtIndexPath:(NSIndexPath *)path;
- (void)registerClass:(Class)cls forDecorationViewOfKind:(NSString *)kind;
@end
@interface UICollectionViewFlowLayout : UICollectionViewLayout
@property (nonatomic) CGFloat minimumLineSpacing, minimumInteritemSpacing;
@property (nonatomic) CGSize itemSize, estimatedItemSize, headerReferenceSize, footerReferenceSize;
@property (nonatomic) UICollectionViewScrollDirection scrollDirection;
@property (nonatomic) UIEdgeInsets sectionInset;
@property (nonatomic) BOOL sectionHeadersPinToVisibleBounds, sectionFootersPinToVisibleBounds;
@end
@interface UICollectionView : UIScrollView
- (instancetype)initWithFrame:(CGRect)frame collectionViewLayout:(UICollectionViewLayout *)layout;
@property (nonatomic, weak) id<UICollectionViewDataSource> dataSource;
@property (nonatomic, strong) UICollectionViewLayout *collectionViewLayout;
@property (nonatomic) BOOL allowsSelection, allowsMultipleSelection;
- (void)registerClass:(Class)cls forCellWithReuseIdentifier:(NSString *)identifier;
- (void)registerClass:(Class)cls forSupplementaryViewOfKind:(NSString *)kind withReuseIdentifier:(NSString *)identifier;
- (__kindof UICollectionViewCell *)dequeueReusableCellWithReuseIdentifier:(NSString *)identifier forIndexPath:(NSIndexPath *)path;
- (__kindof UICollectionReusableView *)dequeueReusableSupplementaryViewOfKind:(NSString *)kind withReuseIdentifier:(NSString *)identifier forIndexPath:(NSIndexPath *)path;
- (void)reloadData;
- (void)insertItemsAtIndexPaths:(NSArray<NSIndexPath *> *)paths;
- (void)deleteItemsAtIndexPaths:(NSArray<NSIndexPath *> *)paths;
- (void)moveItemAtIndexPath:(NSIndexPath *)path toIndexPath:(NSIndexPath *)to;
- (void)performBatchUpdates:(void (^)(void))updates completion:(void (^)(BOOL finished))completion;
- (void)scrollToItemAtIndexPath:(NSIndexPath *)path atScrollPosition:(UICollectionViewScrollPosition)place animated:(BOOL)animated;
- (NSInteger)numberOfItemsInSection:(NSInteger)section;
- (UICollectionViewCell *)cellForItemAtIndexPath:(NSIndexPath *)path;
- (UICollectionViewLayoutAttributes *)layoutAttributesForItemAtIndexPath:(NSIndexPath *)path;
@property (nonatomic, readonly) NSArray<NSIndexPath *> *indexPathsForSelectedItems;
@property (nonatomic, readonly) NSArray<__kindof UICollectionViewCell *> *visibleCells;
@end
@interface UICollectionViewController : UIViewController <UICollectionViewDataSource, UICollectionViewDelegate>
- (instancetype)initWithCollectionViewLayout:(UICollectionViewLayout *)layout;
@property (nonatomic, strong) UICollectionView *collectionView;
@end
@interface NSCollectionLayoutDimension : NSObject
+ (instancetype)fractionalWidthDimension:(CGFloat)f;
+ (instancetype)fractionalHeightDimension:(CGFloat)f;
+ (instancetype)absoluteDimension:(CGFloat)f;
+ (instancetype)estimatedDimension:(CGFloat)f;
@end
@interface NSCollectionLayoutSize : NSObject
+ (instancetype)sizeWithWidthDimension:(NSCollectionLayoutDimension *)w heightDimension:(NSCollectionLayoutDimension *)h;
@end
@interface NSCollectionLayoutItem : NSObject
+ (instancetype)itemWithLayoutSize:(NSCollectionLayoutSize *)size;
@property (nonatomic) NSDirectionalEdgeInsets contentInsets;
@end
@interface NSCollectionLayoutGroup : NSCollectionLayoutItem
+ (instancetype)horizontalGroupWithLayoutSize:(NSCollectionLayoutSize *)size subitems:(NSArray<NSCollectionLayoutItem *> *)items;
+ (instancetype)verticalGroupWithLayoutSize:(NSCollectionLayoutSize *)size subitem:(NSCollectionLayoutItem *)item count:(NSInteger)count;
@end
@interface NSCollectionLayoutBoundarySupplementaryItem : NSCollectionLayoutItem
+ (instancetype)boundarySupplementaryItemWithLayoutSize:(NSCollectionLayoutSize *)size elementKind:(NSString *)kind alignment:(NSInteger)alignment;
@property (nonatomic) BOOL pinToVisibleBounds;
@end
@interface NSCollectionLayoutDecorationItem : NSCollectionLayoutItem
+ (instancetype)backgroundDecorationItemWithElementKind:(NSString *)kind;
@end
@interface UICollectionLayoutListConfiguration : NSObject
- (instancetype)initWithAppearance:(NSInteger)appearance;
@end
@protocol NSCollectionLayoutContainer <NSObject>
@property (nonatomic, readonly) CGSize contentSize;
@end
@protocol NSCollectionLayoutEnvironment <NSObject>
@property (nonatomic, readonly) id<NSCollectionLayoutContainer> container;
@end
@interface NSCollectionLayoutSection : NSObject
+ (instancetype)sectionWithGroup:(NSCollectionLayoutGroup *)group;
+ (instancetype)sectionWithListConfiguration:(UICollectionLayoutListConfiguration *)c layoutEnvironment:(id<NSCollectionLayoutEnvironment>)e;
@property (nonatomic) NSDirectionalEdgeInsets contentInsets;
@property (nonatomic) CGFloat interGroupSpacing;
@property (nonatomic) NSInteger orthogonalScrollingBehavior;
@property (nonatomic, copy) NSArray<NSCollectionLayoutBoundarySupplementaryItem *> *boundarySupplementaryItems;
@property (nonatomic, copy) NSArray<NSCollectionLayoutDecorationItem *> *decorationItems;
@end
@interface UICollectionViewCompositionalLayout : UICollectionViewLayout
- (instancetype)initWithSectionProvider:(NSCollectionLayoutSection * (^)(NSInteger section, id<NSCollectionLayoutEnvironment> environment))provider;
@end

// ---- the application ----

@class UIApplication;
@protocol UIApplicationDelegate <NSObject>
@optional
- (BOOL)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)options;
- (void)applicationDidBecomeActive:(UIApplication *)application;
@end
@interface UIApplication : UIResponder
@property (class, readonly) UIApplication *sharedApplication;
@property (nonatomic, weak) id<UIApplicationDelegate> delegate;
@end
@class UISceneSession, UIWindowScene, UISceneConnectionOptions;
@interface UISceneConfiguration : NSObject
+ (instancetype)configurationWithName:(NSString *)name sessionRole:(NSString *)role;
@property (nonatomic) Class delegateClass;
@end
@interface UISceneSession : NSObject
@property (nonatomic, readonly) NSString *role;
@end
@interface UIScene : UIResponder
@end
@interface UIWindowScene : UIScene
@end
@interface UIWindow (Scenes)
- (instancetype)initWithWindowScene:(UIWindowScene *)scene;
@end
int UIApplicationMain(int argc, char *argv[], NSString *principal, NSString *delegate);

#endif
