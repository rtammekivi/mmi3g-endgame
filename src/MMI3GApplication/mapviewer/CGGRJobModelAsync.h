#ifndef CGGRJOBMODELASYNC_H
#define CGGRJOBMODELASYNC_H

#pragma interface

struct CGGRJobPair {
    CGGRJobPair(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

struct CGGRJobArea {
    CGGRJobArea(const CGGRJobPair &corner, const CGGRJobPair &size);

    int m_values[4];
};

struct CGGRJobVector {
    CGGRJobVector(const CGGRJobVector &other) : m_x(other.m_x), m_y(other.m_y) {}

    double m_x;
    double m_y;
};

class CGGRJob {
public:
    void update(int x, int y, int width, int height) __asm__("FUN_0931fdc0");
};

class CGGRImageJob : public CGGRJob {
public:
    CGGRImageJob(int image, int x, int y, int width, int height);

private:
    int m_0[12];
};

class CGGRLineJob : public CGGRJob {
public:
    CGGRLineJob(int line, int x, int y, int width, int height, int left, int top, int right, int bottom,
                int color);

private:
    int m_0[92];
};

class CGGRJobQueue {
public:
    void add(CGGRJob *job) __asm__("FUN_0931ddb4");
};

class CGGRJobModel {
public:
    void addImage(int image, int x, int y, int width, int height) __asm__("FUN_0932156c");
    void addLine(int line, int x, int y, int width, int height, int left, int top, int right, int bottom,
                 int color) __asm__("FUN_09321634");
    void updateJob(int id, int x, int y, int width, int height) __asm__("FUN_09321738");

private:
    CGGRJob *findJob(int id, int &index) const __asm__("FUN_09321228");
    void replaceJob(CGGRJob *job, int index) __asm__("FUN_093216c4");

    CGGRJobQueue *m_queue;
};

struct CGGRImage {
    ~CGGRImage();

    int m_id;
    CGGRImage *m_next;
};

class CGGRJobBase {
public:
    virtual ~CGGRJobBase();

private:
    int m_4;
};

class CGGRImageQueue : public CGGRJobBase {
public:
    virtual ~CGGRImageQueue();

private:
    CGGRImage *m_first;
};

class CGGRPositionedJob {
public:
    ~CGGRPositionedJob();
    void draw(const CGGRJobPair &offset, int target, int state) const __asm__("FUN_0932184c");

private:
    int m_image;
    CGGRJobPair m_position;
    CGGRJobPair m_size;
    int m_scale[2];
    int m_color;
};

void drawImageArea(int target, int state, int image, const CGGRJobArea &area, const int *scale, const int &color,
                   int isVisible) __asm__("FUN_08d09450");

struct CGGRJobList {
    CGGRJobList();
    ~CGGRJobList();
    CGGRPositionedJob *&at(int index) __asm__("FUN_09321958");
    void insert(int index, int n, CGGRPositionedJob *const *jobs) __asm__("FUN_09321b28");
    void append(CGGRPositionedJob *const &job) { insert(m_count, 1, &job); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGGRPositionedJob **m_data;
    CGGRPositionedJob *m_default;
};

struct CGGRJobTransform {
    CGGRJobVector transform(const CGGRJobVector &point) const __asm__("FUN_092b2114");
};

class CGGRPositionJobs {
public:
    CGGRPositionJobs(const CGGRJobVector &position);
    ~CGGRPositionJobs();
    void addText(CGGRPositionedJob *job) __asm__("FUN_09321c28");
    void addImage(CGGRPositionedJob *job) __asm__("FUN_09321c54");
    int showNextImage() __asm__("FUN_093218cc");
    int draw(const CGGRJobTransform &view, int target, int state) __asm__("FUN_0932198c");

private:
    CGGRJobVector m_position;
    CGGRJobList m_images;
    CGGRJobList m_texts;
    int m_shownImage;
};

#endif
