// A session that loads from a server outside of the app, on the machine that runs it: everything a task can ask for, and streams that come piece by piece.
// peer: arriving.py
#import <Foundation/Foundation.h>
extern int printf(const char *, ...); extern int usleep(unsigned); extern char *getenv(const char *); extern double CFAbsoluteTimeGetCurrent(void);
@class NSURLSessionTask;
@interface NSInputStream : NSObject + (instancetype)inputStreamWithData:(NSData *)d; @end
@interface NSHTTPURLResponse : NSURLResponse @property (readonly) NSInteger statusCode; - (NSString *)valueForHTTPHeaderField:(NSString *)f; @end
@interface NSURLSessionConfiguration : NSObject @property (class, readonly) NSURLSessionConfiguration *defaultSessionConfiguration; @property (copy) NSDictionary *HTTPAdditionalHeaders; @property double timeoutIntervalForRequest; @end
@interface NSURLSession (More) + (NSURLSession *)sessionWithConfiguration:(NSURLSessionConfiguration *)c delegate:(id)d delegateQueue:(NSOperationQueue *)q; - (NSURLSessionDataTask *)dataTaskWithURL:(NSURL *)u; - (NSURLSessionDataTask *)uploadTaskWithRequest:(NSURLRequest *)r fromData:(NSData *)d; - (id)downloadTaskWithURL:(NSURL *)u completionHandler:(void (^)(NSURL *, NSURLResponse *, NSError *))f; @end
@interface NSMutableURLRequest (More) - (void)setHTTPMethod:(NSString *)m; - (void)setValue:(NSString *)v forHTTPHeaderField:(NSString *)f; - (void)setHTTPBody:(NSData *)d; - (void)setHTTPBodyStream:(NSInputStream *)s; - (void)setTimeoutInterval:(double)t; @end
@interface NSURLSessionTask (More) - (void)cancel; - (void)suspend; - (void)resume; - (NSURLResponse *)response; @end
@interface NSData (More) + (instancetype)dataWithContentsOfURL:(NSURL *)u; @end
@interface NSMutableData (More) + (instancetype)dataWithLength:(NSUInteger)n; @end

static dispatch_semaphore_t done;
static NSURL *at(NSString *p) { return [NSURL URLWithString:[p hasPrefix:@"/"] ? [NSString stringWithFormat:@"%s%@", getenv("PEER"), p] : p]; }
static const char *said(NSError *e) { return e ? [NSString stringWithFormat:@"%@ %ld", e.domain, (long)e.code].UTF8String : "no error"; }
static void show(const char *what, NSData *d, NSURLResponse *r, NSError *e) {
    NSString *s = !d ? @"nil" : d.length > 100 ? [NSString stringWithFormat:@"%lu bytes", (unsigned long)d.length] : [[NSString alloc] initWithData:d encoding:4];
    printf("%s: %ld '%s' %s %s\n", what, r ? (long)((NSHTTPURLResponse *)r).statusCode : -1, s.UTF8String, r.URL.path.UTF8String ?: "nil", said(e));
}
static void ask(NSURLSession *s, const char *what, NSURLRequest *q) {
    [[s dataTaskWithRequest:q completionHandler:^(NSData *d, NSURLResponse *r, NSError *e) { show(what, d, r, e); dispatch_semaphore_signal(done); }] resume]; dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
}
static NSMutableURLRequest *to(NSString *method, NSString *path) { NSMutableURLRequest *q = [NSMutableURLRequest requestWithURL:at(path)]; q.HTTPMethod = method; return q; }

@interface Watch : NSObject { @public int pieces, most, held; NSInteger answer; double first, last; NSMutableData *all; } @end
@implementation Watch
- (void)URLSession:(NSURLSession *)s dataTask:(NSURLSessionDataTask *)t didReceiveResponse:(NSHTTPURLResponse *)r completionHandler:(void (^)(NSInteger))go {
    printf("response %ld %s, %d pieces so far\n", (long)r.statusCode, [r valueForHTTPHeaderField:@"content-type"].UTF8String ?: "of no type", pieces);
    void (^later)(NSInteger) = [go copy]; NSInteger a = answer; dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 100000000), dispatch_get_global_queue(0, 0), ^{ later(a); });
}
- (void)URLSession:(NSURLSession *)s dataTask:(NSURLSessionDataTask *)t didReceiveData:(NSData *)d {
    pieces++; [all appendData:d]; last = CFAbsoluteTimeGetCurrent(); if (pieces == 1) first = last;
    if (held && pieces == held) { [(id)t suspend]; int had = pieces; dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 300000000), dispatch_get_global_queue(0, 0), ^{ printf("held: %s\n", pieces == had ? "nothing came" : "went on"); [(id)t resume]; }); }
    if (most && pieces >= most) [(id)t cancel];
}
- (void)URLSession:(NSURLSession *)s task:(NSURLSessionTask *)t didSendBodyData:(long long)n totalBytesSent:(long long)a totalBytesExpectedToSend:(long long)e { printf("sent %lld of %lld\n", a, e); }
- (void)URLSession:(NSURLSession *)s task:(NSURLSessionTask *)t didCompleteWithError:(NSError *)e { printf("complete: %s\n", said(e)); dispatch_semaphore_signal(done); }
@end
static Watch *watch(NSInteger answer, int most, int held) { Watch *w = [Watch new]; w->answer = answer; w->most = most; w->held = held; w->all = [NSMutableData new]; return w; }

int main(void) {
    @autoreleasepool {
        done = dispatch_semaphore_create(0);
        printf("environment: '%s' '%s'\n", getenv("TWO"), getenv("EMPTY"));
        NSURLSession *one = [NSURLSession sharedSession];
        for (NSString *p in @[@"/plain", @"/pieces", @"/open", @"/moved", @"/round", @"/away", @"/nothing", @"/missing", @"/broken", @"/slow", @"/large"]) ask(one, p.UTF8String, to(@"GET", p));
        ask(one, "head", to(@"HEAD", @"/plain"));
        NSURLSessionConfiguration *c = [NSURLSessionConfiguration defaultSessionConfiguration]; c.HTTPAdditionalHeaders = @{@"X-Mine": @"yes"}; c.timeoutIntervalForRequest = 0.5;
        NSURLSession *own = [NSURLSession sessionWithConfiguration:c delegate:nil delegateQueue:nil];
        for (NSString *m in @[@"POST", @"PUT", @"PATCH", @"DELETE"]) { NSMutableURLRequest *q = to(m, @"/echo"); [q setHTTPBody:[@"some body" dataUsingEncoding:4]]; [q setValue:@"Basic b3Blbg==" forHTTPHeaderField:@"Authorization"]; ask(own, m.UTF8String, q); }
        NSMutableURLRequest *q = to(@"PUT", @"/echo"); [q setHTTPBodyStream:[NSInputStream inputStreamWithData:[@"a stream" dataUsingEncoding:4]]]; ask(own, "stream", q);
        q = to(@"POST", @"/echo"); [q setHTTPBody:[NSMutableData dataWithLength:5000000]]; ask(own, "large", q);
        ask(own, "never", to(@"GET", @"/never"));
        q = to(@"GET", @"/never"); [q setTimeoutInterval:0.2]; ask(one, "not for long", q);
        for (NSString *p in @[@"http://192.0.2.1/plain", @"http://127.0.0.2/", @"http://localhost.example.com/", @"http://0.0.0.0/", @"https://localhost/", @"http://localhost:1/"]) ask(one, p.UTF8String, to(@"GET", p));
        [[own downloadTaskWithURL:at(@"/large") completionHandler:^(NSURL *u, NSURLResponse *r, NSError *e) { show("download", [NSData dataWithContentsOfURL:u], r, e); dispatch_semaphore_signal(done); }] resume]; dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);

        // Modified to measure pieces 50 ms apart after the response hold.
        Watch *w = watch(1, 6, 0); NSURLSession *s = [NSURLSession sessionWithConfiguration:c delegate:w delegateQueue:nil];
        [[s dataTaskWithURL:at(@"/timed-events")] resume];
        usleep(200000); ask(own, "meanwhile", to(@"GET", @"/plain")); dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
        printf("%d pieces, apart: %s\n", w->pieces, w->last - w->first > 0.15 && w->last - w->first < 2 ? "as sent" : [NSString stringWithFormat:@"%f", w->last - w->first].UTF8String);
        w = watch(0, 0, 0); s = [NSURLSession sessionWithConfiguration:c delegate:w delegateQueue:nil]; [[s dataTaskWithURL:at(@"/events")] resume]; dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER); printf("refused: %d pieces\n", w->pieces);
        w = watch(1, 9, 3); s = [NSURLSession sessionWithConfiguration:c delegate:w delegateQueue:nil]; [[s dataTaskWithURL:at(@"/events")] resume]; dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
        w = watch(1, 0, 0); s = [NSURLSession sessionWithConfiguration:c delegate:w delegateQueue:nil]; [[s dataTaskWithURL:at(@"/large")] resume]; dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER); printf("all: %lu, several pieces: %d\n", (unsigned long)w->all.length, w->pieces > 1);
        w = watch(1, 0, 0); s = [NSURLSession sessionWithConfiguration:c delegate:w delegateQueue:nil]; [[s uploadTaskWithRequest:to(@"POST", @"/echo") fromData:[@"uploaded" dataUsingEncoding:4]] resume]; dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER); printf("%s\n", [[NSString alloc] initWithData:w->all encoding:4].UTF8String);
        w = watch(1, 0, 0); s = [NSURLSession sessionWithConfiguration:c delegate:w delegateQueue:nil]; [[s dataTaskWithURL:at(@"/broken")] resume]; dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
        NSURLSessionDataTask *t = [own dataTaskWithRequest:to(@"GET", @"/never") completionHandler:^(NSData *d, NSURLResponse *r, NSError *e) { show("stopped", d, r, e); dispatch_semaphore_signal(done); }]; [t resume]; usleep(200000); [(id)t cancel]; dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
    }
    return 0;
}
